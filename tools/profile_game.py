# Where does the DLL spend its time? Samples the running game of the automated tests and prints the functions by their share.
#
#   python -I tools\profile_game.py [seconds] [--callers FUNCTION]
#
# For a game that tools\run_autotest.ps1 has started (Logs\AutoTest_game.txt has its process), while the AI plays. Only the game of the
# tests: each sample stops its main thread for a moment (200 times a second). The names come from symbols\ (tools\save_symbols.ps1).
#
#   own      the function itself is running (or, for the exe and the C runtime, one of theirs)
#   with     it is somewhere on the stack: it, or something it has called. The stack is scanned for addresses after a call, so an old one
#            can be among them: a guide, not an exact number
# --callers FUNCTION: for the samples with this function on the stack, the functions that stand next above it (its callers)

import array
import collections
import ctypes
import os
import struct
import sys
import time
from ctypes import wintypes

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import crashdump

LOGS = os.path.join(os.path.expanduser('~'), 'Documents', 'My Games', 'Beyond the Sword(J)', 'Logs')
STACK_BYTES = 0x8000
PAUSE = 0.005
SHOWN = 45

kernel = ctypes.WinDLL('kernel32', use_last_error=True)


class MODULEENTRY32(ctypes.Structure):
	_fields_ = [('dwSize', wintypes.DWORD), ('th32ModuleID', wintypes.DWORD), ('th32ProcessID', wintypes.DWORD), ('GlblcntUsage', wintypes.DWORD),
		('ProccntUsage', wintypes.DWORD), ('modBaseAddr', ctypes.c_void_p), ('modBaseSize', wintypes.DWORD), ('hModule', wintypes.HMODULE),
		('szModule', ctypes.c_char * 256), ('szExePath', ctypes.c_char * 260)]


class THREADENTRY32(ctypes.Structure):
	_fields_ = [('dwSize', wintypes.DWORD), ('cntUsage', wintypes.DWORD), ('th32ThreadID', wintypes.DWORD), ('th32OwnerProcessID', wintypes.DWORD),
		('tpBasePri', wintypes.LONG), ('tpDeltaPri', wintypes.LONG), ('dwFlags', wintypes.DWORD)]


kernel.CreateToolhelp32Snapshot.restype = wintypes.HANDLE
kernel.OpenProcess.restype = wintypes.HANDLE
kernel.OpenThread.restype = wintypes.HANDLE
for name in ('Module32First', 'Module32Next', 'Thread32First', 'Thread32Next'):
	getattr(kernel, name).argtypes = [wintypes.HANDLE, ctypes.c_void_p]
kernel.ReadProcessMemory.argtypes = [wintypes.HANDLE, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
kernel.CloseHandle.argtypes = [wintypes.HANDLE]
kernel.GetThreadTimes.argtypes = [wintypes.HANDLE] + [ctypes.POINTER(ctypes.c_uint64)] * 4
for name in ('Wow64SuspendThread', 'ResumeThread'):
	getattr(kernel, name).argtypes = [wintypes.HANDLE]
kernel.Wow64GetThreadContext.argtypes = [wintypes.HANDLE, ctypes.c_void_p]


def entries(kind, pid, structure, first, following):
	snapshot = kernel.CreateToolhelp32Snapshot(kind, pid)
	entry = structure()
	entry.dwSize = ctypes.sizeof(structure)
	found = []
	more = first(snapshot, ctypes.byref(entry))
	while more:
		found.append(structure.from_buffer_copy(entry))
		more = following(snapshot, ctypes.byref(entry))
	kernel.CloseHandle(snapshot)
	return found


def busiest_thread(pid):
	"""The thread of the game: the one that uses the processor"""
	threads = []
	for entry in entries(0x4, 0, THREADENTRY32, kernel.Thread32First, kernel.Thread32Next):
		if entry.th32OwnerProcessID == pid:
			handle = kernel.OpenThread(0x2 | 0x8 | 0x40, False, entry.th32ThreadID)		# suspend, context, query
			if handle:
				threads.append(handle)

	def used(handle):
		times = [ctypes.c_uint64() for i in range(4)]
		kernel.GetThreadTimes(handle, *[ctypes.byref(value) for value in times])
		return times[2].value + times[3].value
	before = [used(handle) for handle in threads]
	time.sleep(0.5)
	return max(zip(threads, before), key=lambda pair: used(pair[0]) - pair[1])[0]


def main(argv):
	callers = None
	if '--callers' in argv:
		i = argv.index('--callers')
		callers = argv[i + 1]
		del argv[i:i + 2]
	seconds = float(argv[0]) if argv else 30.0
	pid = int(open(os.path.join(LOGS, 'AutoTest_game.txt')).read().split()[0])
	modules = entries(0x8 | 0x10, pid, MODULEENTRY32, kernel.Module32First, kernel.Module32Next)
	if not any(module.szModule.lower() == b'civ4beyondsword.exe' for module in modules):
		sys.exit('profile_game: the game of the automated tests is not running')
	dll = [module for module in modules if module.szModule.lower() == b'cvgamecoredll.dll'][0]
	base, size = dll.modBaseAddr, dll.modBaseSize
	pe = crashdump.PeFile(dll.szExePath.decode('mbcs'))
	path, matched = crashdump.find_symbols(pe.stamp)
	if not matched:
		sys.exit('profile_game: no symbols of this DLL in symbols\\')
	symbols = crashdump.Symbols(path, base, size)
	process = kernel.OpenProcess(0x10, False, pid)		# read its memory
	thread = busiest_thread(pid)

	context = ctypes.create_string_buffer(716)
	stack = ctypes.create_string_buffer(STACK_BYTES)
	samples = []
	end = time.perf_counter() + seconds
	while time.perf_counter() < end:
		struct.pack_into('<I', context, 0, 0x10003)		# control and integer registers
		if kernel.Wow64SuspendThread(thread) == 0xffffffff:
			break
		count = ctypes.c_size_t()
		if kernel.Wow64GetThreadContext(thread, context):
			eip, = struct.unpack_from('<I', context, 0xb8)
			esp, = struct.unpack_from('<I', context, 0xc4)
			length = STACK_BYTES
			while length >= 0x400 and not kernel.ReadProcessMemory(process, esp, stack, length, ctypes.byref(count)):
				length //= 2		# the end of the stack is nearer
		kernel.ResumeThread(thread)
		values = array.array('I')
		values.frombytes(stack.raw[:count.value & ~3])
		samples.append((eip, [value for value in values if base <= value < base + size]))
		time.sleep(PAUSE)

	names = {}

	def function(address):
		if address not in names:
			names[address] = symbols.name(address).split('+0x')[0]
		return names[address]

	calls = {}

	def frames(values):
		found = []
		for value in values:
			if value not in calls:
				calls[value] = pe.follows_call(value - base)
			if calls[value]:
				name = function(value)
				if not found or found[-1] != name:
					found.append(name)
		return found

	own, inside, above = collections.Counter(), collections.Counter(), collections.Counter()
	for eip, values in samples:
		stacked = frames(values)
		if base <= eip < base + size:
			name = function(eip)
			if not stacked or stacked[0] != name:
				stacked.insert(0, name)
		else:
			module = [m.szModule.decode('mbcs') for m in modules if m.modBaseAddr <= eip < m.modBaseAddr + m.modBaseSize]
			name = '[%s]' % (module[0] if module else 'elsewhere')
			stacked.insert(0, name)
		own[name] += 1
		inside.update(set(stacked))
		if callers and callers in stacked:
			above.update(stacked[stacked.index(callers) + 1:][:1])
	total = max(1, len(samples))
	print('%d samples in %.0f seconds, %s' % (total, seconds, path))
	if callers:
		print('\ncallers of %s (%.1f %% of the time)' % (callers, 100.0 * inside[callers] / total))
		for name, count in above.most_common(20):
			print('%6.1f %%  %s' % (100.0 * count / total, name))
		return
	print('\n   own   function')
	for name, count in own.most_common(SHOWN):
		print('%5.1f %%  %s' % (100.0 * count / total, name))
	print('\n  with   function')
	for name, count in inside.most_common(SHOWN * 2):
		print('%5.1f %%  %s' % (100.0 * count / total, name))


if __name__ == '__main__':
	main(sys.argv[1:])
