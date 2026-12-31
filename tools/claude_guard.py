# The hook of Claude Code before every Bash and PowerShell command (.claude\settings.json): refuses the commands that have gone wrong
# again and again although a note about them exists, and says what to use instead. A mistake that is made a second time gets a rule here.
#
#   python -I tools\claude_guard.py            as the hook: reads the call as JSON from stdin, prints a refusal or nothing
#   python -I tools\claude_guard.py --test     checks the rules with the commands at the end of this file
#
# The rules see the commands of a line, not the text in quotes, heredocs and comments: a commit message may name what is refused.
# If this script fails, the command runs (exit code 1 is only a warning for Claude Code).

import json
import os
import re
import sys

REPOS = 'c:/claudecode/civ4mod'		# the start of the path of both worktrees, in small letters

PYTHON_STDIN = ('This python gets no script: with an empty heredoc, < /dev/null (also after a heredoc: the last redirection counts) or no input it '
	'starts the REPL, which hangs until the time limit and burns a CPU core. Leave the line out, or write the script to a file in the '
	'scratchpad, then: timeout 60 python -I <file> < /dev/null')
SED_IN_PLACE = ('sed -i turns the CRLF of the files in this repository into LF. Use the Edit tool, or sed -b -i, which keeps CRLF ($ then stands '
	'after the CR, so a pattern with $ needs \\r$).')
GIT_ADD_ALL = 'git add . and git add -A are not used here (CLAUDE.md: Codex works in the same folder). Name the files to add.'
START_GAME = ('Do not start Civ4 by hand: the quotes and the working folder go wrong. powershell -ExecutionPolicy Bypass -File tools\\launch.ps1 '
	'starts it for the user, tools\\run_autotest.ps1 for the automated tests.')


class Word:
	def __init__(self, text, quoted):
		self.text = text
		self.quoted = quoted		# it starts with a quote
		self.empty = False		# a heredoc without text


def split_commands(line, powershell):
	"""[(it gets the output of the command before it, its words)]. Heredocs and here-strings become the word <<, redirections stay words of their own."""
	commands = []
	words = []
	text = ''
	quoted = False
	open_word = False
	heredocs = []
	piped = False
	escape = '`' if powershell else '\\'
	i = 0

	def end_word():
		nonlocal text, quoted, open_word
		if open_word:
			words.append(Word(text, quoted))
		text = ''
		quoted = False
		open_word = False

	def end_command(pipe=False):
		nonlocal words, piped
		end_word()
		if words:
			commands.append((piped, words))
			words = []
			piped = pipe

	while i < len(line):
		c = line[i]
		if powershell and line[i:i + 2] in ("@'", '@"') and not open_word:
			end = line.find('\n' + line[i + 1] + '@', i)
			words.append(Word(line[i + 2:end] if end >= 0 else '', True))
			i = end + 3 if end >= 0 else len(line)
			continue
		if c == escape and i + 1 < len(line):
			if line[i + 1] == '\n' or line[i + 1:i + 3] == '\r\n':
				end_word()
				i = line.index('\n', i) + 1
				continue
			text += line[i + 1]
			open_word = True
			i += 2
			continue
		if c in '\'"':
			quoted = quoted or not open_word
			open_word = True
			i += 1
			while i < len(line) and line[i] != c:
				if c == '"' and line[i] == escape and i + 1 < len(line):
					i += 1
				text += line[i]
				i += 1
			i += 1
			continue
		if c == '#' and not open_word:
			end = line.find('\n', i)
			i = end if end >= 0 else len(line)
			continue
		heredoc = None if powershell or line[i:i + 3] == '<<<' else re.match(r'<<-?[ \t]*(["\']?)([\w.-]+)\1', line[i:])
		if heredoc:
			end_word()
			words.append(Word('<<', False))
			words[-1].empty = True
			heredocs.append((heredoc.group(2), words[-1]))
			i += heredoc.end()
			continue
		if c == '\n' and heredocs:
			end_command()
			i += 1
			while heredocs and i < len(line):
				end = line.find('\n', i)
				body = line[i:end if end >= 0 else len(line)]
				i = end + 1 if end >= 0 else len(line)
				if body.strip() == heredocs[0][0]:
					heredocs.pop(0)
				elif body.strip():
					heredocs[0][1].empty = False
			continue
		if c in '<>':
			end_word()
			run = re.match(r'[<>]+(&\d?)?', line[i:]).group(0)
			words.append(Word(run, False))
			i += len(run)
			continue
		if c in '|&;\n(){}':
			end_command(c == '|' and line[i + 1:i + 2] != '|')
			i += 1
			continue
		if c in ' \t\r':
			end_word()
			i += 1
			continue
		text += c
		open_word = True
		i += 1
	end_command()
	return commands


def program(word):
	"""The name of the program without its folder, in small letters."""
	return re.sub(r'\.exe$', '', re.split(r'[\\/]', word.text)[-1].lower())


def without_prefix(words):
	"""The command without what can stand before it: VAR=value, timeout 60, time, do, xargs -0 and so on."""
	words = list(words)
	while words:
		name = program(words[0])
		if not words[0].quoted and (re.match(r'\w+=', words[0].text) or name in ('do', 'then', 'else', 'if', 'while', 'until', '!', 'time', 'nohup', 'exec', 'command', 'winpty', '.')):
			words.pop(0)
		elif words[0].text.startswith('$') and len(words) > 1 and words[1].text == '=':
			del words[:2]
		elif name in ('timeout', 'env', 'xargs', 'nice'):
			words.pop(0)
			while words and (words[0].text.startswith('-') or re.match(r'\w+=|[\d.]+[smhd]?$|\{\}$', words[0].text)):
				words.pop(0)
		else:
			break
	return words


def has_no_script(piped, words):
	"""Python that would read its script from stdin, where there is none."""
	i = 1
	while i < len(words):
		text = words[i].text
		if re.match(r'-[A-Za-z]*[cm]', text) or text in ('-V', '-VV', '-h', '-?') or text.startswith('--'):
			return False
		if text == '-':
			break
		if text[0:1] in ('<', '>'):
			i += 1 if text == '<<' else 2
		elif text in ('-X', '-W'):
			i += 2
		elif text.startswith('-') or re.match(r'\d$', text) and i + 1 < len(words) and words[i + 1].text.startswith('>'):
			i += 1
		else:
			return False		# a script
	inputs = [i for i in range(len(words)) if words[i].text.startswith('<') and not words[i].quoted]
	if inputs:
		word = words[inputs[-1]]
		return word.empty or word.text == '<' and words[inputs[-1] + 1].text.lower() in ('/dev/null', 'nul')
	return not piped


def full_path(folder, path, variables):
	"""In small letters with /. The Git Bash form /c/... becomes c:/... A path with an unknown variable counts as one in the folder."""
	path = re.sub(r'\$(env:)?\{?(\w+)\}?', lambda m: variables.get(m.group(2)) or os.environ.get(m.group(2)) or m.group(0), path)
	path = path.replace('\\', '/')
	path = re.sub(r'^/([A-Za-z])(/|$)', r'\1:/', path)
	if not re.match(r'[A-Za-z]:|/|~', path):
		path = folder.rstrip('/') + '/' + path
	drive, rest = os.path.splitdrive(path)
	parts = []
	for part in rest.split('/'):
		if part == '..' and parts:
			parts.pop()
		elif part not in ('', '.', '..'):
			parts.append(part)
	return (drive + '/' + '/'.join(parts)).lower()


def in_repo(path):
	return path.startswith(REPOS)


def is_bad_sed(words, folder, variables):
	options = [word.text for word in words[1:] if not word.quoted and word.text.startswith('-')]
	in_place = [o for o in options if o.startswith('--in-place') or re.match(r'-[bnErsuz]*i', o)]
	if not in_place or '--binary' in options or any(re.match(r'-[nErsuz]*b', o) for o in options):
		return False
	files = [word.text for word in words[1:] if not word.text.startswith('-')]
	if not [o for o in options if re.match(r'-[bnErsuz]*[ef]$|--expression|--file', o)]:
		files = files[1:]		# the first one is the script
	return any(in_repo(full_path(folder, f, variables)) for f in files) if files else in_repo(folder)


def is_bad_add(words, folder, variables):
	i = 1
	while i < len(words) and words[i].text.startswith('-'):
		if words[i].text == '-C' and i + 1 < len(words):
			folder = full_path(folder, words[i + 1].text, variables)
		i += 2 if words[i].text in ('-C', '-c') else 1
	if i >= len(words) or words[i].text != 'add' or not in_repo(folder):
		return False
	texts = [word.text for word in words[i + 1:]]
	places = [text for text in texts if not text.startswith('-')]
	everything = [text for text in texts if text == '--all' or re.match(r'-[a-zA-Z]*A', text)]
	return any(text in ('.', './', '*', ':/') for text in places) or bool(everything) and not places


def refusal(line, folder, powershell, depth=0):
	"""Why this command line is refused, or None."""
	starts = re.search(r'[\\/]civ4beyondsword(\.exe)?\b', line, re.I)
	variables = {}
	for piped, words in split_commands(line, powershell):
		if not words[0].quoted and re.match(r'\w+=', words[0].text):
			variables.update([words[0].text.split('=', 1)])
		elif words[0].text.startswith('$') and len(words) > 2 and words[1].text == '=':
			variables[words[0].text[1:]] = words[2].text
		words = without_prefix(words)
		if not words:
			continue
		name = program(words[0])
		if name in ('cd', 'pushd', 'set-location', 'push-location', 'sl'):
			places = [word.text for word in words[1:] if not word.text.startswith('-')]
			if places:
				folder = full_path(folder, places[0], variables)
		elif re.match(r'(python|py|python3|python[\d.]+)$', name):
			if has_no_script(piped, words):
				return PYTHON_STDIN
		elif name == 'sed':
			if is_bad_sed(words, folder, variables):
				return SED_IN_PLACE
		elif name == 'git':
			if is_bad_add(words, folder, variables):
				return GIT_ADD_ALL
		elif name.startswith('civ4beyondsword') or name in ('start-process', 'start', 'saps', 'invoke-item', 'ii', 'explorer') and starts:
			return START_GAME
		elif name in ('bash', 'sh', 'powershell', 'pwsh', 'cmd') and depth < 2:
			for i in range(1, len(words) - 1):
				if words[i].text.lower() in ('-c', '-command', '-lc', '/c', '//c'):
					inner = refusal(' '.join(word.text for word in words[i + 1:]), folder, name in ('powershell', 'pwsh'), depth + 1)
					if inner:
						return inner
					break
	return None


def test():
	repo = 'c:/claudecode/civ4mod'
	scratch = 'C:/Users/x/AppData/Local/Temp/claude/scratchpad'
	game = "C:\\Program Files (x86)\\CYBERFRONT\\Sid Meier's Civilization 4(J)\\Beyond the Sword(J)\\Civ4BeyondSword.exe"
	bash = False
	powershell = True
	cases = [
		(PYTHON_STDIN, bash, "python -I - <<'E'\nE\ngit status"),
		(PYTHON_STDIN, bash, "python -I - <<'E' </dev/null\nprint(1)\nE"),
		(PYTHON_STDIN, bash, "python -I - 2>/dev/null; cat > a.py <<'E'\nprint(1)\nE"),
		(PYTHON_STDIN, bash, 'cd /c/x && timeout 60 python -I - a b < /dev/null'),
		(PYTHON_STDIN, bash, 'python -I - </dev/null 2>/dev/null &'),
		(PYTHON_STDIN, bash, 'for f in a b; do\n  python - "$f"\ndone'),
		(PYTHON_STDIN, bash, 'x=$(python -I -)'),
		(PYTHON_STDIN, powershell, 'python'),
		(None, bash, "python -I - a b 2>&1 <<'E' | head -3\nprint(1)\nE"),
		(None, bash, "python <<'E'\nprint(1)\nE"),
		(None, bash, 'cat a.py | python -I -'),
		(None, powershell, "@'\nprint(1)\n'@ | python -I -"),
		(None, bash, 'python -I a.py - < /dev/null'),
		(None, bash, 'python -I -c "print(1)"'),
		(None, bash, 'python -Ic "print(1)"'),
		(None, bash, 'python -m json.tool a.json'),
		(None, bash, 'python -V; python --version'),
		(None, bash, 'python -I -X utf8 a.py'),
		(None, bash, 'which python; tasklist | grep -i python'),
		(None, bash, "cat > a.py <<'E'\npython -I -\nsed -i s/a/b/ x\nE\npython -I a.py"),
		(None, bash, 'git commit -m "Refuse python - and sed -i and git add -A"'),
		(None, bash, 'grep -rn "python -I -" docs # python -'),
		(SED_IN_PLACE, bash, "sed -i 's/a/b/' docs/x.md"),
		(SED_IN_PLACE, bash, "cd /c/claudeCode/civ4mod-master && sed -i.bak -e 's/a/b/' x"),
		(SED_IN_PLACE, bash, "sed -Ei 's/a/b/' /c/claudeCode/civ4mod/x"),
		(SED_IN_PLACE, bash, "grep -l a docs/* | xargs sed -i 's/a/b/'"),
		(SED_IN_PLACE, bash, 'bash -c "sed -i s/a/b/ x"'),
		(None, bash, "sed -b -i 's/a/b/' docs/x.md"),
		(None, bash, "sed -bi 's/a/b/' docs/x.md"),
		(None, bash, "sed -n '1,5p' docs/x.md; sed 's/-i/b/' x"),
		(None, bash, "cd %s && sed -i 's/a/b/' x" % scratch),
		(None, bash, "sed -i 's/a/b/' %s/x" % scratch),
		(None, bash, 'S=%s; sed -i s/a/b/ "$S/x"' % scratch),
		(SED_IN_PLACE, bash, 'for f in docs/*.md; do sed -i s/a/b/ "$f"; done'),
		(SED_IN_PLACE, bash, 'R=/c/claudeCode/civ4mod-master; cd /tmp; sed -i s/a/b/ "$R/x"'),
		(None, bash, "S='%s'; sed -i s/a/b/ $S/x" % scratch),
		(GIT_ADD_ALL, bash, 'git add -A && git commit -m x'),
		(GIT_ADD_ALL, bash, 'git -C /c/claudeCode/civ4mod-master add .'),
		(GIT_ADD_ALL, powershell, 'git add --all; git status'),
		(None, bash, 'git add docs/a.md tools/.x; git add -u; git log --all'),
		(None, bash, 'git add -A docs/planning tools/x.py'),
		(None, bash, 'cd /c/other/repo && git add -A'),
		(START_GAME, powershell, 'Start-Process -FilePath "%s" -ArgumentList "x"' % game),
		(START_GAME, powershell, '$exe = "%s"; Start-Process $exe' % game),
		(START_GAME, powershell, '& "%s" "mod= mods\\x"' % game),
		(START_GAME, bash, '"/c/Program Files (x86)/x/Civ4BeyondSword.exe" mod=x &'),
		(None, powershell, 'Get-Process -Name Civ4BeyondSword | Select-Object Id; powershell -File tools\\launch.ps1'),
		(None, powershell, 'Get-Item "%s"' % game),
		(None, bash, 'tasklist | grep -i Civ4BeyondSword'),
	]
	wrong = 0
	for expected, shell, line in cases:
		found = refusal(line, repo, shell)
		if found != expected:
			wrong += 1
			print('WRONG: %r\n  expected %r\n  found    %r' % (line, expected, found))
	print('claude_guard: %d commands, %d wrong' % (len(cases), wrong))
	return 1 if wrong else 0


def main():
	if '--test' in sys.argv:
		return test()
	call = json.loads(sys.stdin.buffer.read().decode('utf-8'))
	line = call.get('tool_input', {}).get('command', '')
	reason = refusal(line, full_path('c:', call.get('cwd', ''), {}), call.get('tool_name') == 'PowerShell')
	if reason:
		print(json.dumps({'hookSpecificOutput': {'hookEventName': 'PreToolUse', 'permissionDecision': 'deny',
			'permissionDecisionReason': 'tools/claude_guard.py: ' + reason}}))
	return 0


if __name__ == '__main__':
	sys.exit(main())
