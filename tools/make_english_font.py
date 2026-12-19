# Make the English edition of GameFont.tga and GameFont_75.tga.
#
# The mod adds symbols to the font sheets of the Japanese edition. The English edition of the base game has
# the same sheets with a few other symbols drawn, in another part of the sheet. So the English font is
#   the English sheet, with every pixel that the mod changed (mod != Japanese original) taken from the mod.
# The pixels the mod changed must not overlap the pixels where the two editions differ (checked here).
#
# Usage (Python 3, run with -I):
#   python -I tools\make_english_font.py JP_ASSETS_DIRS EN_ASSETS_DIRS OUT_DIR
# where JP_ASSETS_DIRS / EN_ASSETS_DIRS are Assets folders joined with ";" in the order the game looks for files
# (BtS, Warlords, base), and OUT_DIR gets Assets\res\Fonts\GameFont.tga and GameFont_75.tga.
# A sheet that the mod does not have is skipped: the English edition then uses its own.
# Exit code: 0 = done, 1 = a sheet cannot be made.

import os
import sys

NAMES = ['GameFont.tga', 'GameFont_75.tga']


def find(folders, relative):
	for folder in folders:
		path = os.path.join(folder, relative)
		if os.path.isfile(path):
			return path
	return None


def read_tga(path):
	"""Return (data, offset of the pixels, pixel count). Only uncompressed 32 bit sheets are accepted."""
	data = open(path, 'rb').read()
	id_length = data[0]
	image_type = data[2]
	width = data[12] | (data[13] << 8)
	height = data[14] | (data[15] << 8)
	bits = data[16]
	if image_type != 2 or bits != 32 or data[1] != 0:
		raise ValueError('%s: not an uncompressed 32 bit TGA' % path)
	offset = 18 + id_length
	count = width * height
	if len(data) < offset + count * 4:
		raise ValueError('%s: the pixel data is cut off' % path)
	return data, offset, count


def make(jp_path, en_path, mod_path, out_path):
	jp, jp_offset, count = read_tga(jp_path)
	en, en_offset, en_count = read_tga(en_path)
	mod, mod_offset, mod_count = read_tga(mod_path)
	if not (count == en_count == mod_count) or jp[:18] != en[:18] or jp[:18] != mod[:18]:
		raise ValueError('the three sheets do not have the same size')
	if en[en_offset:en_offset + count * 4] == jp[jp_offset:jp_offset + count * 4]:
		# The English sheet and the Japanese one always differ. The Japanese patch for the Steam edition overwrites the
		# English sheets with the Japanese ones; a mod font made from them shows katakana in place of the yield icons
		raise ValueError('%s is the same as the Japanese sheet (an install with the Japanese patch?). Use a copy from before the patch' % en_path)
	result = bytearray(en)
	taken = 0
	overlap = 0
	for i in range(count):
		a = jp_offset + i * 4
		b = en_offset + i * 4
		c = mod_offset + i * 4
		if mod[c:c + 4] != jp[a:a + 4]:
			if en[b:b + 4] != jp[a:a + 4]:
				overlap += 1
			result[b:b + 4] = mod[c:c + 4]
			taken += 1
	if overlap:
		raise ValueError('%d pixels were changed by both the mod and the English edition' % overlap)
	if not os.path.isdir(os.path.dirname(out_path)):
		os.makedirs(os.path.dirname(out_path))
	open(out_path, 'wb').write(bytes(result))
	return taken


def main(argv):
	if len(argv) != 4:
		print(__doc__)
		return 1
	repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
	jp_folders = argv[1].split(';')
	en_folders = argv[2].split(';')
	failed = False
	for name in NAMES:
		relative = os.path.join('res', 'Fonts', name)
		jp = find(jp_folders, relative)
		en = find(en_folders, relative)
		mod = os.path.join(repo, 'Assets', relative)
		if not os.path.isfile(mod):
			# The mod keeps the font of the game, so the English edition uses its own sheet
			print('%s: not in the mod, the English edition keeps its own' % name)
			continue
		if jp is None or en is None or not os.path.isfile(mod):
			print('ERROR: %s is in the mod but not found in the Japanese or the English edition' % name)
			failed = True
			continue
		try:
			taken = make(jp, en, mod, os.path.join(argv[3], 'Assets', relative))
		except ValueError as e:
			print('ERROR: %s' % e)
			failed = True
			continue
		print('%s: %d pixels of the mod' % (name, taken))
	return 1 if failed else 0


if __name__ == '__main__':
	sys.exit(main(sys.argv))
