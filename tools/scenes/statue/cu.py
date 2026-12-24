import numpy as np;from lk import view;from PIL import Image;import sys
def sheet(P,I,out='/tmp/a.png'):
    A=[view(P,I,((2,-1),0,(0,1)),900,(-.26,-.02,.36,.72)),view(P,I,((0,-1),0,(2,-1)),900,(-.24,.12,.36,.72)),view(P,I,((0,1),0,(2,1)),900,(-.12,.24,.36,.72))]
    W=Image.new('RGB',(sum(a.width for a in A),900));x=0
    for a in A:W.paste(a,(x,0));x+=a.width
    W.save(out)
def rot(P,a):
    c,s=np.cos(a),np.sin(a);Q=P.copy();Q[:,0]=c*P[:,0]+s*P[:,2];Q[:,2]=-s*P[:,0]+c*P[:,2];return Q
if __name__=='__main__':
    d=np.load('sg.npz');P,I=d['P'],d['I'];sheet(P,I)
    # slices: which x extents exist at z=.15 for y levels
    for y in np.arange(.4,.7,.02):
        q=(abs(P[:,1]-y)<.006)&(P[:,2]>.09)&(P[:,0]>-.05);print(round(y,2),q.sum(),P[q][:,0].min().round(3),P[q][:,0].max().round(3),P[q][:,2].min().round(3),P[q][:,2].max().round(3))
