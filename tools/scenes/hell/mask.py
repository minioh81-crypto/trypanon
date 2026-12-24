import sys,time,cv2,numpy as np,onnxruntime as ort,os
from upscale import cell
o=ort.SessionOptions();o.intra_op_num_threads=2;o.enable_mem_pattern=False;o.enable_cpu_mem_arena=False
S={k:ort.InferenceSession(f,o,providers=['CPUExecutionProvider']) for k,f in (('b','BiRefNet-general-bb_swin_v1_tiny-epoch_232.onnx'),('a','isnet-anime.onnx')) if k in sys.argv[2]}
for n in map(int,sys.argv[1].split(',')):
    I=cv2.cvtColor(cv2.imread(f'u{n}.png'),cv2.COLOR_BGR2RGB);H,W=I.shape[:2]
    for k,s in S.items():
        t=time.time();x=cv2.resize(I,(1024,1024),interpolation=cv2.INTER_AREA).astype(np.float32)/255
        x=(x-np.float32([.485,.456,.406]))/(np.float32([.229,.224,.225]) if k=='b' else 1)
        y=s.run(None,{s.get_inputs()[0].name:x.transpose(2,0,1)[None].astype(np.float32)})[0][0,0]
        if k=='b':y=1/(1+np.exp(-y))
        else:y=(y-y.min())/(y.max()-y.min())
        cv2.imwrite(f'm{k}{n}.png',(cv2.resize(y,(W,H))*255).clip(0,255).astype(np.uint8));print(n,k,round(time.time()-t,1),flush=True)
