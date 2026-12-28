# Glow around the lit letters and the captions with their times in seconds
import sys,numpy as np
from PIL import Image,ImageFilter,ImageDraw,ImageFont,ImageChops
FT='/System/Library/Fonts/HelveticaNeue.ttc'
def schein(im,k=1):
    a=np.asarray(im).astype(float);r,g,b=a[...,0],a[...,1],a[...,2];m=np.maximum(np.clip((r-205)/30,0,1)*np.clip((r-b-12)/25,0,1),np.clip((g-205)/30,0,1)*np.clip((g-r-12)/25,0,1))   # orange or green
    s=Image.fromarray((a*m[...,None]).astype('uint8'));w=im.width/1400
    for rad,f in((5,.75),(16,.7),(45,.5)): im=ImageChops.screen(im,s.filter(ImageFilter.GaussianBlur(rad*w)).point(lambda v:int(v*f*k)))
    return im
CAP=[(0,2.7,'1','Lay the printed front face down','on a soft, clean cloth'),(2.7,5.3,'2','Put in the LED matrix','LEDs down, cables up'),(5.3,7.9,'3','Set the carrier on top','thread the matrix cables through the grid'),
(7.9,10.5,'4','Fasten the carrier','8 screws M3 x 10, crosswise, only until the tabs touch'),(10.5,13,'5','Push in the USB-C socket','solder its wires first, opening faces the bottom'),(13,16,'6','Strap down the ESP32','2 cable ties, hand-tight; data wire on GPIO 32'),
(16,18.9,'7','Snap in the Wago clamps','221-413 for 5 V and ground, 221-412 for data'),(18.9,22,'8','5 V: socket, matrix, ESP32','power supply unplugged!'),(22,24.5,'9','Ground: socket, matrix, ESP32',''),(24.5,27,'10','USB data wires to the ESP32','optional, for updates by cable'),(27,30,'11','Data: GPIO 32 to DIN of the matrix','now measure for shorts and test with little light'),
(30,32.6,'12','Put on the lid','cable channel faces the bottom'),(32.6,34.8,'13','Close it','4 screws M3 x 12, hand-tight'),(34.8,38.1,'14','Set it in the stand','or hang it on the wall'),(38.1,99,'','Plug it in','')]
def text(im,s):
    c=[c for c in CAP if c[0]<=s<c[1]][0];q=min(1,(s-c[0])/.3)
    o=Image.new('RGBA',im.size,(0,0,0,0));d=ImageDraw.Draw(o);h=im.height;A=ImageFont.truetype(FT,34,index=1);B=ImageFont.truetype(FT,23)
    x=36
    y=h-100 if c[4] else h-76
    w=max(d.textlength(c[3],font=A)+(58 if c[2] else 0),d.textlength(c[4],font=B)+(58 if c[2] else 0))+44
    d.rounded_rectangle((x-14,y-14,x+w-14,h-24),14,fill=(20,24,30,int(205*q)));x+=6
    if c[2]: d.text((x,y-5),c[2],font=A,fill=(255,150,60,int(255*q)));x+=54
    d.text((x,y-5),c[3],font=A,fill=(255,255,255,int(255*q)))
    if c[4]: d.text((x,y+37),c[4],font=B,fill=(205,212,220,int(255*q)))
    return Image.alpha_composite(im.convert('RGBA'),o).convert('RGB')
