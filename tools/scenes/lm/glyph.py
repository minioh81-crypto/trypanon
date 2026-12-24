# 글자 → 거리 지도(동전·활자·현판용)
import numpy as np,sys
from PIL import Image,ImageDraw,ImageFont
from scipy.ndimage import distance_transform_edt as E
CH="常平通寶寬永康熙天下測雨臺經壹兩金銀純地水火風空千子日月山川人大福貴安齊刀南海正品元佛文字書印龍吉祥勤政殿崇禮門光化黃鶴樓敎泰態姬路城名古屋鳥伏見淸水寺祈年國王之劍越自作用中心八達奉世土太和"
CH=''.join(dict.fromkeys(CH))
f=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSerifCJK-Black.ttc',256,index=1)
N=96;out=[]
for c in CH:
    i=Image.new('L',(320,320));d=ImageDraw.Draw(i);d.text((160,160),c,font=f,fill=255,anchor='mm');a=np.array(i)>128
    ys,xs=np.where(a);cy,cx=(ys.min()+ys.max())/2,(xs.min()+xs.max())/2
    s=E(~a)-E(a);im=Image.fromarray(s.astype('f4'))
    im=im.transform((N,N),Image.AFFINE,(300/N,0,cx-150,0,300/N,cy-150),Image.BILINEAR);out.append(np.array(im)/256.)
np.array(out,dtype='f4').tofile('glyph.bin');open('glyph.txt','w').write(CH);print(len(CH))
