#!/usr/bin/env python3
"""App icon: the author's hero idle frame on the sky colour. Usage: gen_app_icon.py"""
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
HERO = ROOT / "assets/art/original/world1_hero_idle_01.png"
OUT = ROOT / "assets/art/ai/ios/Assets.xcassets/AppIcon.appiconset/icon.png"
SKY = (236, 192, 191)
SIZE, SCALE = 1024, 32

hero = Image.open(HERO).convert("RGBA")
hero = hero.resize((hero.width * SCALE, hero.height * SCALE), Image.NEAREST)
icon = Image.new("RGBA", (SIZE, SIZE), SKY + (255,))
icon.alpha_composite(hero, ((SIZE - hero.width) // 2, (SIZE - hero.height) // 2))
icon.convert("RGB").save(OUT)
