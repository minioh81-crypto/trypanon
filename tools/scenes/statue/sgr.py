import asyncio,base64,io,sys,math
from playwright.async_api import async_playwright
from PIL import Image
# usage: tt.py file.glb outbase W H yaw0 pitch zm [ry]
async def main():
    a=sys.argv;src,out=a[1],a[2];W,H=int(a[3]),int(a[4]);y0,pt,zm=float(a[5]),float(a[6]),float(a[7])
    async with async_playwright() as p:
        b=await p.chromium.launch(args=['--use-gl=swiftshader','--enable-webgl','--ignore-gpu-blocklist'])
        pg=await b.new_page();pg.set_default_timeout(600000);await pg.goto('http://127.0.0.1:8765/sgr.html');print(await pg.evaluate(f"load('{src}')"))
        for i in (range(24) if len(a)<9 else map(int,a[8].split(','))):
            d=await pg.evaluate(f"shot({W},{H},{y0+i*math.pi*2/24},{pt},{zm})");Image.open(io.BytesIO(base64.b64decode(d.split(',')[1]))).save(f'{out}_f{i:02d}.png')
        await b.close()
asyncio.run(main())
