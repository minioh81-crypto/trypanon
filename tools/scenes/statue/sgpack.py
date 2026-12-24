from PIL import Image
A='/home/claude/trypanon/assets/landmark/'
F=[Image.open(f'/tmp/render/sg_f{i:02d}.png').convert('RGBA') for i in range(24)]
b=[im.getchannel('A').point(lambda v:255 if v>20 else 0).getbbox() for im in F];B=tuple(f(x[k] for x in b) for k,f in enumerate((min,min,max,max)))
W,H=B[2]-B[0],B[3]-B[1];s=min(396/W,638/H)
for n in range(2):
  S=Image.new('RGBA',(2388,1280))
  for i in range(12):
    im=F[n*12+i].crop(B).resize((round(W*s),round(H*s)),Image.LANCZOS);S.paste(im,((i%6)*398+round(199-W*s/2),(i//6)*640+639-round(H*s)))
  S.save(A+f'life_seokgul_{"ab"[n]}.webp',quality=86,method=6)
p=F[0].crop(b[0]);p.resize((round(720*p.width/p.height),720),Image.LANCZOS).save(A+'seokgul.webp',quality=88,method=6);print(W*s,H*s,p.size)
