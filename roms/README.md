# ROMs de Teste

Este diretório não inclui binários de ROMs de terceiros para respeitar licenças e direitos autorais de seus respectivos autores.

> **Nota de auditoria:** arquivos `*.ch8` e `*.rom` colocados nesta pasta são ignorados automaticamente pelo `.gitignore`.

## Onde obter ROMs para validação

- **[Timendus/chip8-test-suite](https://github.com/Timendus/chip8-test-suite)** (licença **GPL-3.0**) — suíte de testes recomendada para validar opcodes, flags e renderização (ex.: `1-chip8-logo.ch8`, `2-ibm-logo.ch8`, `3-corax+.ch8`, `4-flags.ch8`).
- **[JohnEarnest/Octo](https://github.com/JohnEarnest/Octo)** e **[CHIP-8 Archive](https://johnearnest.github.io/chip8Archive/)** — coletânea de ROMs e jogos públicos/open-source.

## Como executar

1. Baixe a ROM desejada e salve-a em `roms/` (por exemplo, `roms/1-chip8-logo.ch8`).
2. A partir da raiz do projeto compilado, execute:

```bash
./build/bin/chip8 roms/1-chip8-logo.ch8
```
