# Puts glow and captions on out/frames, out/hero.png and the fronts from still.py (out/*-*.png) and writes the results to ../../../docs. Needs ffmpeg
import sys,os,glob,subprocess
from pathlib import Path
from captions import *
from concurrent.futures import ProcessPoolExecutor
HERE=Path(__file__).resolve().parent;R=str(HERE/'out')+'/';D=str(HERE/'../../../docs')+'/'
def f(p):
    n=int(p[-8:-4]);s=n/24;im=Image.open(p).convert('RGB');im=schein(im) if s>38.2 else im;text(im,s).save(R+f'done/{n:04d}.png',compress_level=1)
if __name__=='__main__':
    if os.path.exists(R+'hero.png'): schein(Image.open(R+'hero.png').convert('RGB')).save(D+'images/clock.jpg',quality=90,optimize=True)
    for p in Path(R).glob('*-*.png'): schein(Image.open(p).convert('RGB')).save(D+f'images/front-{p.stem}.jpg',quality=90,optimize=True)
    os.makedirs(R+'done',exist_ok=True);L=sorted(glob.glob(R+'frames/0*.jpg')+glob.glob(R+'frames/1*.jpg'))
    if not L: sys.exit('No frames of the film, only the still pictures are done')
    assert [int(p[-8:-4]) for p in L]==list(range(len(L))),len(L);print(len(L),'frames')
    with ProcessPoolExecutor(6) as p: list(p.map(f,L))
    ff=['ffmpeg','-y','-loglevel','error','-framerate','24','-i',R+'done/%04d.png']
    subprocess.run(ff+['-c:v','libx264','-preset','slow','-crf','21','-pix_fmt','yuv420p','-movflags','+faststart',D+'assembly.mp4'],check=True)
    F=[Image.open(R+f'done/{n:04d}.png').resize((800,450),Image.LANCZOS) for n in range(0,len(L),2)]
    F[0].save(D+'images/assembly.webp',save_all=True,append_images=F[1:],duration=[83]*(len(F)-1)+[2500],loop=0,quality=60,method=4)
    subprocess.run(['ls','-la',D+'assembly.mp4',D+'images/assembly.webp'])
