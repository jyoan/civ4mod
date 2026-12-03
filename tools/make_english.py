# Make the English edition of the Python files of the mod.
#
# The Japanese edition (CYBERFRONT) of the base game Python files marks its changes like this:
#
#   # >>> CYBERFRONT // text: adjust
#   #<tab>original English line          (commented out, "#" in column 0)
#   <tab>line of the Japanese edition    (the code that runs)
#   # <<< CYBERFRONT
#
# The English edition keeps the commented-out original lines and drops the others. Lines of the
# mod outside these blocks are kept as they are.
#
# Usage (Python 3, run with -I):
#   python -I tools\make_english.py OUT_DIR       write the changed files to OUT_DIR\Assets\Python\...
#   python -I tools\make_english.py --check       only check that every block is well formed
#
# Python files without a marker are not written: the package takes them from Assets\ unchanged.
# The files keep CRLF and ASCII. Exit code: 0 = done, 1 = a block is broken.

import os
import sys

BEGIN = '# >>> CYBERFRONT'
END = '# <<< CYBERFRONT'


def convert(lines, name):
	"""Return (new lines, number of blocks) or raise ValueError with a message."""
	out = []
	count = 0
	inside = False
	begin_line = 0
	for number, line in enumerate(lines, 1):
		text = line.rstrip('\r\n')
		if text.startswith(BEGIN):
			if inside:
				raise ValueError('%s line %d: block started inside the block of line %d' % (name, number, begin_line))
			inside = True
			begin_line = number
			count += 1
			continue
		if text.startswith(END):
			if not inside:
				raise ValueError('%s line %d: end of a block without a start' % (name, number))
			inside = False
			continue
		if inside:
			# "#" in column 0 is the original line; everything else belongs to the Japanese edition
			if text.startswith('#'):
				out.append(line[1:])
			continue
		out.append(line)
	if inside:
		raise ValueError('%s line %d: block is not closed' % (name, begin_line))
	return out, count


def main(argv):
	repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
	source = os.path.join(repo, 'Assets', 'Python')
	check = len(argv) == 2 and argv[1] == '--check'
	if not check and len(argv) != 2:
		print(__doc__)
		return 1
	failed = False
	total = 0
	for folder, dirs, files in os.walk(source):
		dirs[:] = [d for d in dirs if d != '__pycache__']
		for name in sorted(files):
			if not name.endswith('.py'):
				continue
			path = os.path.join(folder, name)
			relative = os.path.relpath(path, source)
			data = open(path, 'rb').read()
			if b'CYBERFRONT' not in data:
				continue
			lines = data.decode('ascii').splitlines(True)
			try:
				new_lines, count = convert(lines, relative)
			except ValueError as e:
				print('ERROR: %s' % e)
				failed = True
				continue
			total += count
			print('%s: %d blocks' % (relative, count))
			if check:
				continue
			target = os.path.join(argv[1], 'Assets', 'Python', relative)
			if not os.path.isdir(os.path.dirname(target)):
				os.makedirs(os.path.dirname(target))
			open(target, 'wb').write(''.join(new_lines).encode('ascii'))
	print('%d blocks' % total)
	return 1 if failed else 0


if __name__ == '__main__':
	sys.exit(main(sys.argv))
