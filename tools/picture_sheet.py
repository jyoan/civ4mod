# Puts pictures that the automated tests have taken side by side, to look at several at once (tools\run_autotest.ps1 -Cases SCREENS).
#
#   python -I tools\picture_sheet.py [--columns 2] [--scale 0.9] [--part x0,y0,x1,y1] [--out sheet.png] name [name ...]
#
# The names are those of Logs\AutoTest_pictures without .png, and can have a * in them: "congress_*" takes all of that case, in the order of
# their names. A path of another picture works too. --part takes only this part of the window of 1280x800: 860,75,1265,560 is a popup,
# 128,0,1152,785 a page of the pedia or an advisor. The sheet goes to _sheet.png in the same folder. Needs Pillow (pip install pillow).

import argparse
import glob
import os
import sys

from PIL import Image

PICTURES = os.path.join(os.path.expanduser('~'), 'Documents', 'My Games', 'Beyond the Sword(J)', 'Logs', 'AutoTest_pictures')
GAP = 4
COLOR = (255, 0, 255)


def find(name):
	"""The files of a name"""
	if os.path.isfile(name):
		return [name]
	files = [path for path in sorted(glob.glob(os.path.join(PICTURES, name + '.png'))) if not os.path.basename(path).startswith('_')]
	if not files:
		raise SystemExit('ERROR: no picture %s in %s' % (name, PICTURES))
	return files


def main():
	parser = argparse.ArgumentParser()
	parser.add_argument('names', nargs='+')
	parser.add_argument('--columns', type=int, default=2)
	parser.add_argument('--scale', type=float, default=0.9)
	parser.add_argument('--part', default='0,0,1280,800')
	parser.add_argument('--out', default=os.path.join(PICTURES, '_sheet.png'))
	options = parser.parse_args()
	part = tuple(int(number) for number in options.part.split(','))
	files = [path for name in options.names for path in find(name)]
	width, height = [int((part[i + 2] - part[i]) * options.scale) for i in (0, 1)]
	columns = min(options.columns, len(files))
	rows = (len(files) + columns - 1) // columns
	sheet = Image.new('RGB', (columns * (width + GAP) - GAP, rows * (height + GAP) - GAP), COLOR)
	for i, path in enumerate(files):
		picture = Image.open(path).convert('RGB').crop(part).resize((width, height), Image.LANCZOS)
		sheet.paste(picture, ((i % columns) * (width + GAP), (i // columns) * (height + GAP)))
		print('row %d, column %d: %s' % (i // columns + 1, i % columns + 1, os.path.basename(path)))
	sheet.save(options.out)
	print('%s: %d x %d' % (options.out, sheet.width, sheet.height))
	return 0


if __name__ == '__main__':
	sys.exit(main())
