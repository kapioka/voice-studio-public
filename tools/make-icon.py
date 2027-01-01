from PIL import Image,ImageDraw
from pathlib import Path
import argparse
parser=argparse.ArgumentParser();parser.add_argument('output',type=Path);p=parser.parse_args().output
im=Image.new('RGBA',(512,512),(0,0,0,0));d=ImageDraw.Draw(im)
d.rounded_rectangle((24,24,488,488),radius=106,fill='#c9c3b8')
d.rounded_rectangle((17,15,481,479),radius=106,fill='#eeece8',outline='#fffdfa',width=6)
d.rounded_rectangle((118,99,394,391),radius=74,fill='#d4d0c8')
d.rounded_rectangle((111,92,387,383),radius=74,fill='#f6f4ee')
d.rounded_rectangle((209,141,303,284),radius=47,fill='#ffbd3d',outline='#b67d23',width=4)
d.arc((176,184,336,325),0,180,fill='#525853',width=18)
d.line((256,326,256,365),fill='#525853',width=18)
d.line((215,365,297,365),fill='#525853',width=18)
for y in (179,205,231):d.line((232,y,280,y),fill='#fff6dd',width=7)
im.save(p,format='ICO',sizes=[(16,16),(24,24),(32,32),(48,48),(64,64),(128,128),(256,256)])
