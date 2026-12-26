# PS1craft Survival Pack (v0.1 alpha)

Порт и адаптация выживания для PlayStation 1 (PSX / PSn00bSDK):
- `main.c` — инициализация GPU/GTE, контроллера DualShock/PS1, CD-ROM и главный игровой цикл (320x240).
- `ps1craft_survival.h` / `ps1craft_survival.c` — система выживания, голод, насыщение, броня, прочность инструментов, дроп, возрождение и HUD под экран PS1 (320x240).
- `data_loader.h` / `data_loader.c` — загрузчик конфигов из `data/` (`cdrom:\DATA` или локально `data/`).
- `Makefile` — сборка `.exe` для PS1 через PSn00bSDK.
- `data/` — все ресурсы, текстуры, модели, языки, шрифты и конфиги (`survival.cfg`, `hunger.cfg`, `armor.cfg`, `items.cfg`).
