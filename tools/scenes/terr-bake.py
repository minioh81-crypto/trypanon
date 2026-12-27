#!/usr/bin/env python3
"""무한의 땅 원정 섬·해양 유전 바다 8곳 지도 굽기(v697) → assets/map/isl.webp · sea_<바다>.webp
게임 안 TERR.bake(높이 계산)를 그대로 돌려 파일로 저장. INF_REG 자리·재료 색(infIslN)이나 PS 색을 바꾸면 다시 구울 것. 사용: python3 tools/scenes/terr-bake.py"""
import asyncio,sys,base64,io,pathlib
R=pathlib.Path(__file__).resolve().parents[2];sys.path.insert(0,str(R/'tools/tests'))
import _common as C
from playwright.async_api import async_playwright
from PIL import Image
async def main():
    url=C.page("window.__B=(k,z)=>TERR.bake(k,z);",'terr.html')
    async with async_playwright() as p:
        b=await p.chromium.launch(args=C.GL);pg=await b.new_page();await C.prep(pg);await pg.goto(url);await pg.wait_for_timeout(1500)
        for k in ['isl','east','west','south','ind','pac','atl','arc','ant']:
            d=await pg.evaluate("([k,z])=>__B(k,z)",[k,1.7]);im=Image.open(io.BytesIO(base64.b64decode(d.split(',')[1]))).convert('RGB')
            f=R/'assets/map'/('isl.webp' if k=='isl' else f'sea_{k}.webp');im.save(f,quality=80,method=6);print(f.name,im.size,f.stat().st_size//1024,'KB')
        await b.close()
asyncio.run(main())
