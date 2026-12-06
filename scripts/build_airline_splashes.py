"""Render five airline SVGs to compact RGB332 startup spans.
Requires cairosvg and Pillow. UA retains its existing compiled globe asset.
"""
from pathlib import Path
import io
import cairosvg
from PIL import Image,ImageDraw
root=Path(__file__).resolve().parents[1]
spans=[];maps=[];previews=[]
for code in ['DL','AA','WN','B6','AS']:
 png=cairosvg.svg2png(url=str(root/'data/logos'/f'{code}.svg'),output_width=800)
 logo=Image.open(io.BytesIO(png)).convert('RGBA');logo.thumbnail((200*3,80*3))
 im=Image.new('RGB',(720,720),'white');im.paste(logo,((720-logo.width)//2,(720-logo.height)//2),logo)
 im=im.resize((240,240),Image.Resampling.LANCZOS)
 # Keep the SVG colors while storing only 8-bit RGB332 span values.
 pix=im.load();start=len(spans)
 for y in range(240):
  row=[]
  for x in range(240):
   r,g,b=pix[x,y];row.append((r&224)|((g&224)>>3)|(b>>6))
  x=0
  while x<240:
   end=x+1
   while end<240 and row[end]==row[x]:end+=1
   spans.append((y,x,end-x,row[x]));x=end
 maps.append((start,len(spans)-start));previews.append((code,im))
h='''// Generated from data/logos; see SOURCES.md. Airline trademarks are separate.
#pragma once
#include <cstdint>
namespace data::airline_splash {
struct Span {uint8_t y,x,length,color;};
struct Map {uint32_t offset,count;};
constexpr Span kSpans[]={
'''+''.join(' {%d,%d,%d,%d},\n'%s for s in spans)+'};\nconstexpr Map kMaps[]={\n'+''.join(' {%d,%d},\n'%v for v in maps)+'};\n}\n'
(root/'include/data/airline_splashes.h').write_text(h)
preview=Image.new('RGB',(1200,270),'#dddddd');d=ImageDraw.Draw(preview)
for i,(code,im) in enumerate(previews):preview.paste(im,(i*240,25));d.text((i*240+110,7),code,fill='black')
preview.save(root.parent/'airline-splash-preview.png')
print('Logo spans',len(spans),'flash bytes',len(spans)*4+len(maps)*8)
