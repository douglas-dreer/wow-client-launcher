# wow-client-launcher

Launcher cross-platform (Windows, Linux, macOS) para o cliente World of Warcraft 3.3.5a (build 12340),
pensado para o projeto white-label de cliente do servidor AzerothCore self-hosted.

## Objetivo

- Localizar a instalação do cliente em cada sistema operacional.
- Ajustar `realmlist.wtf` / `config.wtf` para o servidor configurado (LAN ou público).
- Suportar múltiplas versões/locales do cliente (enUS, enGB, ptBR, esES...).
- Ser apenas um launcher: **não** distribui arquivos do cliente (propriedade da Blizzard).

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

## Licença

GPL-2.0 (ver `LICENSE`).
