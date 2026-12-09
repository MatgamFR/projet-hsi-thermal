# Projet HSI — Contrôleur Thermique Multi-Zones (ARM Cortex-M3 Bare-Metal)

## Répartition des branches
- `main` : socle commun (`shared_mem` généré, headers, `Makefile`)
- `feat/legacy` : Membre 1 (E1) — `src/legacy_serial.c`
- `feat/protocols` : Membre 2 (E2) — `src/protocols.c`
- `feat/algorithm` : Membre 3 (E3) — `src/algorithm.c`
- `feat/integration` : Membre 4 (E4) — `src/main.c`, `src/logger.c`

## Commandes utiles
- Compiler : `make` (doit afficher 0 warning)
- Vérifier la traçabilité : `python3 scripts/check_rtm.py`
- Lancer QEMU : `make run` (quitter avec `Ctrl+A` puis `X`)
