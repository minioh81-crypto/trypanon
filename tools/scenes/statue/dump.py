import asyncio,base64,numpy as np
from playwright.async_api import async_playwright
async def main():
    async with async_playwright() as p:
        b=await p.chromium.launch(args=['--use-gl=swiftshader','--enable-webgl','--ignore-gpu-blocklist']);pg=await b.new_page();await pg.goto('http://127.0.0.1:8765/sg.html');d=await pg.evaluate('dump()')
        B=base64.b64decode;P=np.frombuffer(B(d['p']),'f4').reshape(-1,3);N=np.frombuffer(B(d['n']),'f4').reshape(-1,3);U=np.frombuffer(B(d['u']),'f4').reshape(-1,2);I=np.frombuffer(B(d['i']),'u4').reshape(-1,3)
        np.savez('sg.npz',P=P,N=N,U=U,I=I);open('sg_tex.png','wb').write(B(d['t'].split(',')[1]));print(P.min(0),P.max(0),len(I),d['mx']);await b.close()
asyncio.run(main())
