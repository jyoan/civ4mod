# Reads a crash dump of Civ4 (Windows Error Reporting, %LOCALAPPDATA%\CrashDumps) and prints the exception, where it
# happened in CvGameCoreDLL.dll (function, source file and line) and the likely call stack.
#
#   python -I tools\crashdump.py            the newest Civ4BeyondSword.exe.*.dmp
#   python -I tools\crashdump.py <file.dmp>
#
# The symbols come from symbols\*_<PE timestamp>\ (saved by tools\save_symbols.ps1 at every build), matched by the
# timestamp of the DLL the dump recorded. Without a match it falls back to CvGameCoreDLL\Release and says so: the
# names can then be wrong, because a rebuild moves the code.
# The call stack is a scan of the stack for addresses in the DLL that follow a call instruction, so it can contain a
# few stale entries; the order is from the crash outwards.

import ctypes
import glob
import os
import struct
import sys
from ctypes import wintypes

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DLL_NAME = 'CvGameCoreDLL.dll'
STACK_SCAN_BYTES = 0x8000
MAX_FRAMES = 40

EXCEPTION_NAMES = {
	0xC0000005: 'access violation',
	0xC0000094: 'integer divide by zero',
	0xC0000095: 'integer overflow',
	0xC000008E: 'float divide by zero',
	0xC00000FD: 'stack overflow',
	0xC0000409: 'stack buffer overrun',
	0x80000003: 'breakpoint (assert)',
	0xE06D7363: 'C++ exception',
	0xC0000374: 'heap corruption',
}


def newest_dump():
	folder = os.path.join(os.environ.get('LOCALAPPDATA', ''), 'CrashDumps')
	files = glob.glob(os.path.join(folder, 'Civ4BeyondSword.exe.*.dmp'))
	if not files:
		sys.exit('crashdump: no Civ4BeyondSword.exe.*.dmp in ' + folder)
	return max(files, key=os.path.getmtime)


class Dump(object):
	def __init__(self, path):
		self.data = open(path, 'rb').read()
		sig, ver, count, rva = struct.unpack_from('<4sIII', self.data, 0)
		if sig != b'MDMP':
			sys.exit('crashdump: not a minidump: ' + path)
		self.streams = {}
		for i in range(count):
			kind, size, off = struct.unpack_from('<III', self.data, rva + 12 * i)
			self.streams.setdefault(kind, []).append((size, off))
		self.read_modules()
		self.read_memory()
		self.read_exception()

	def read_modules(self):
		self.modules = []
		for size, off in self.streams.get(4, []):
			count, = struct.unpack_from('<I', self.data, off)
			for j in range(count):
				base, size, checksum, stamp, name_rva = struct.unpack_from('<QIIII', self.data, off + 4 + 108 * j)
				length, = struct.unpack_from('<I', self.data, name_rva)
				name = self.data[name_rva + 4:name_rva + 4 + length].decode('utf-16le')
				self.modules.append((base, size, stamp, name))

	def read_memory(self):
		self.memory = []
		for size, off in self.streams.get(5, []):
			count, = struct.unpack_from('<I', self.data, off)
			for j in range(count):
				start, length, rva = struct.unpack_from('<QII', self.data, off + 4 + 16 * j)
				self.memory.append((start, length, rva))
		for size, off in self.streams.get(9, []):
			count, rva = struct.unpack_from('<QQ', self.data, off)
			for j in range(count):
				start, length = struct.unpack_from('<QQ', self.data, off + 16 + 16 * j)
				self.memory.append((start, length, rva))
				rva += length
		self.memory.sort()

	def read(self, address, size):
		for start, length, rva in self.memory:
			if start <= address and address + size <= start + length:
				return self.data[rva + address - start:rva + address - start + size]
		return None

	def read_exception(self):
		self.exception = None
		if 6 not in self.streams:
			return
		size, off = self.streams[6][0]
		thread, = struct.unpack_from('<I', self.data, off)
		code, flags, record, address, count = struct.unpack_from('<IIQQI', self.data, off + 8)
		params = struct.unpack_from('<%dQ' % min(count, 15), self.data, off + 8 + 32)
		context_size, context_rva = struct.unpack_from('<II', self.data, off + 8 + 152)
		context = self.data[context_rva:context_rva + context_size]
		names = ('edi', 'esi', 'ebx', 'edx', 'ecx', 'eax', 'ebp', 'eip')
		registers = dict(zip(names, struct.unpack_from('<8I', context, 0x9c)))
		registers['esp'], = struct.unpack_from('<I', context, 0xc4)
		self.exception = (thread, code, address, params, registers)

	def module_of(self, address):
		for base, size, stamp, name in self.modules:
			if base <= address < base + size:
				return base, size, stamp, name
		return None


class PeFile(object):
	def __init__(self, path):
		self.data = open(path, 'rb').read()
		pe, = struct.unpack_from('<I', self.data, 0x3c)
		self.stamp, = struct.unpack_from('<I', self.data, pe + 8)
		sections, optional = struct.unpack_from('<HxxxxxxxxxxxxH', self.data, pe + 6)
		table = pe + 24 + optional
		self.sections = []
		for i in range(sections):
			name, vsize, va, rsize, raw = struct.unpack_from('<8sIIII', self.data, table + 40 * i)
			self.sections.append((va, max(vsize, rsize), raw, rsize))

	def read(self, rva, size):
		for va, vsize, raw, rsize in self.sections:
			if va <= rva and rva + size <= va + rsize:
				return self.data[raw + rva - va:raw + rva - va + size]
		return None

	def follows_call(self, rva):
		# call rel32 (E8), call [mem]/reg (FF /2) in its common lengths
		before = self.read(rva - 7, 7)
		if before is None:
			return False
		if before[2] == 0xE8:
			return True
		for length in (2, 3, 6, 7):
			op = before[7 - length]
			modrm = before[8 - length]
			if op == 0xFF and (modrm >> 3) & 7 == 2:
				return True
		return False


def find_symbols(stamp):
	pattern = os.path.join(ROOT, 'symbols', '*_%08x' % stamp)
	for folder in sorted(glob.glob(pattern), reverse=True):
		dll = os.path.join(folder, DLL_NAME)
		if os.path.exists(dll):
			return dll, True
	dll = os.path.join(ROOT, 'CvGameCoreDLL', 'Release', DLL_NAME)
	if os.path.exists(dll) and PeFile(dll).stamp == stamp:
		return dll, True
	return dll, False


class SYMBOL_INFO(ctypes.Structure):
	_fields_ = [('SizeOfStruct', wintypes.ULONG), ('TypeIndex', wintypes.ULONG), ('Reserved', ctypes.c_uint64 * 2),
		('Index', wintypes.ULONG), ('Size', wintypes.ULONG), ('ModBase', ctypes.c_uint64), ('Flags', wintypes.ULONG),
		('Value', ctypes.c_uint64), ('Address', ctypes.c_uint64), ('Register', wintypes.ULONG),
		('Scope', wintypes.ULONG), ('Tag', wintypes.ULONG), ('NameLen', wintypes.ULONG),
		('MaxNameLen', wintypes.ULONG), ('Name', ctypes.c_char * 1024)]


class IMAGEHLP_LINE64(ctypes.Structure):
	_fields_ = [('SizeOfStruct', wintypes.DWORD), ('Key', ctypes.c_void_p), ('LineNumber', wintypes.DWORD),
		('FileName', ctypes.c_char_p), ('Address', ctypes.c_uint64)]


class Symbols(object):
	def __init__(self, dll, base, size):
		self.dbghelp = ctypes.WinDLL('dbghelp.dll')
		self.process = wintypes.HANDLE(0x4356)	# any unique value: no real process is attached
		d = self.dbghelp
		d.SymSetOptions.argtypes = [wintypes.DWORD]
		d.SymInitialize.argtypes = [wintypes.HANDLE, ctypes.c_char_p, wintypes.BOOL]
		d.SymLoadModuleEx.argtypes = [wintypes.HANDLE, wintypes.HANDLE, ctypes.c_char_p, ctypes.c_char_p,
			ctypes.c_uint64, wintypes.DWORD, ctypes.c_void_p, wintypes.DWORD]
		d.SymLoadModuleEx.restype = ctypes.c_uint64
		d.SymFromAddr.argtypes = [wintypes.HANDLE, ctypes.c_uint64, ctypes.POINTER(ctypes.c_uint64),
			ctypes.POINTER(SYMBOL_INFO)]
		d.SymGetLineFromAddr64.argtypes = [wintypes.HANDLE, ctypes.c_uint64, ctypes.POINTER(wintypes.DWORD),
			ctypes.POINTER(IMAGEHLP_LINE64)]
		d.SymSetOptions(0x2 | 0x10 | 0x200)	# undecorated names, line numbers, no error popups
		if not d.SymInitialize(self.process, os.path.dirname(dll).encode('mbcs'), False):
			sys.exit('crashdump: SymInitialize failed')
		if not d.SymLoadModuleEx(self.process, None, dll.encode('mbcs'), None, base, size, None, 0):
			sys.exit('crashdump: could not load the symbols of ' + dll)

	def name(self, address):
		info = SYMBOL_INFO()
		info.SizeOfStruct = 88
		info.MaxNameLen = 1024
		offset = ctypes.c_uint64()
		if not self.dbghelp.SymFromAddr(self.process, address, ctypes.byref(offset), ctypes.byref(info)):
			return '?'
		text = '%s+0x%x' % (info.Name.decode('mbcs', 'replace'), offset.value)
		line = IMAGEHLP_LINE64()
		line.SizeOfStruct = ctypes.sizeof(IMAGEHLP_LINE64)
		displacement = wintypes.DWORD()
		if self.dbghelp.SymGetLineFromAddr64(self.process, address, ctypes.byref(displacement), ctypes.byref(line)):
			text += '  (%s:%d)' % (os.path.basename(line.FileName.decode('mbcs', 'replace')), line.LineNumber)
		return text


def main():
	path = sys.argv[1] if len(sys.argv) > 1 else newest_dump()
	dump = Dump(path)
	print('dump:      %s' % path)
	if dump.exception is None:
		sys.exit('crashdump: the dump has no exception record')
	thread, code, address, params, registers = dump.exception
	print('exception: 0x%08x %s' % (code, EXCEPTION_NAMES.get(code, '')))
	if code == 0xC0000005 and len(params) >= 2:
		print('           %s of address 0x%08x' % ({0: 'read', 1: 'write', 8: 'execute'}.get(params[0], '?'), params[1]))
	print('registers: ' + ' '.join('%s=%08x' % (r, registers[r]) for r in
		('eax', 'ebx', 'ecx', 'edx', 'esi', 'edi', 'ebp', 'esp', 'eip')))

	module = [m for m in dump.modules if m[3].lower().endswith(DLL_NAME.lower())]
	if not module:
		sys.exit('crashdump: %s is not loaded in the dump' % DLL_NAME)
	base, size, stamp, name = module[0]
	print('dll:       %s (timestamp %08x)' % (name, stamp))
	dll, matched = find_symbols(stamp)
	if matched:
		print('symbols:   %s' % dll)
	else:
		print('symbols:   %s  WARNING: not the DLL of the dump; the names below may be wrong' % dll)
	symbols = Symbols(dll, base, size)
	pe = PeFile(dll)

	where = dump.module_of(address)
	print('')
	if where is not None and where[0] == base:
		print('crash at:  ' + symbols.name(address))
	elif where is not None:
		print('crash at:  %s+0x%x (not in %s)' % (os.path.basename(where[3]), address - where[0], DLL_NAME))
	else:
		print('crash at:  0x%08x (no module)' % address)

	print('')
	print('call stack (scanned, innermost first):')
	esp = registers['esp']
	frames = 0
	last = None
	for slot in range(esp, esp + STACK_SCAN_BYTES, 4):
		raw = dump.read(slot, 4)
		if raw is None:
			break
		value, = struct.unpack('<I', raw)
		if not (base <= value < base + size):
			continue
		if not pe.follows_call(value - base):
			continue
		text = symbols.name(value)
		function = text.split('+')[0]
		if function == last:
			continue
		last = function
		print('  ' + text)
		frames += 1
		if frames >= MAX_FRAMES:
			break


if __name__ == '__main__':
	main()
