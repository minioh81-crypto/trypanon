# 72악마·전투 배경 그림 만들기 (v668)
- 원본: 사용자가 준 AI 그림 4장 시트(18마리씩, 저장소에 없음). `upscale.py`의 `S`가 시트 파일 이름.
- 순서: `upscale.py 1,2,…`(4배 키우기 · RealESRGAN_x4plus_anime_6B.pth) → `mask.py 1,2,… a`(몸통 찾기 · isnet-anime.onnx) → `cut.py 1,2,… 모음.png`(배경 지우기·번호 지우기·발밑 그림자, 번호별 조정은 `P`) → 긴 쪽 640px WebP q80 = `assets/hell/dNN.webp`
- `assets/hell/mini.webp`: 도감용 12×6칸(칸 168px). 그림을 바꾸면 같이 다시 만든다.
- `assets/hell/arena0~3.webp`: 보스 전투 배경(하급·중급·상급·왕). AI로 1장 그린 뒤 색만 바꿔 4장.
