# CHIP-8 Emulator

Emulador CHIP-8 escrito em **C++20** com renderização gráfica via **Raylib** e modo integrado de depuração/edição de memória (`Cheat`).

- **Versão do projeto (`CMakeLists.txt`):** `1.0.0`
- **Linguagem:** C++20
- **Build:** CMake `>= 3.14`
- **Biblioteca gráfica:** Raylib

---

## Objetivo

Implementar um interpretador/emulador CHIP-8 modular e enxuto para fins educacionais e de portfólio, separando memória, registradores, CPU/decodificação de opcodes, display, teclado configurável e overlay de depuração em componentes independentes.

---

## Funcionalidades Implementadas

- **Ciclo fetch–decode–execute (`src/cpu.cpp`, `src/opcodes.cpp`):** decodificação e execução do conjunto clássico de opcodes CHIP-8 (famílias `0x0`–`0xF`).
- **Memória RAM de 4 KB (`src/memory.cpp`):** espaço `0x000`–`0xFFF`, fonte hexadecimal padrão (`0`–`F`, 80 bytes) carregada em `0x050` e ROM carregada a partir de `0x200` (tamanho máximo `3584` bytes).
- **Display monocromático 64×32 (`src/display.cpp`):** desenho de sprites via XOR com detecção de colisão em `VF`, renderizado com escala `10×` (janela `640×320` redimensionável) via Raylib.
- **Timers a 60 Hz (`src/cpu.cpp`, `src/main.cpp`):** `DT` (Delay Timer) e `ST` (Sound Timer) decrementados uma vez por frame (~10 instruções/frame ≈ 600 instruções/s).
- **Teclado configurável (`src/keypad.cpp`):** mapeamento padrão de 16 teclas com suporte a arquivo externo `keypad_config`.
- **Modo Cheat/Debug (`src/cheat.cpp`):** overlay em tela alternado por `F1` para inspeção e edição direta de bytes na RAM, além de injeção opcional via arquivo `cheat_file`.

---

## Arquitetura

### Componentes

| Módulo | Arquivos | Responsabilidade |
|--------|----------|------------------|
| `Memory` | `include/memory.hpp`, `src/memory.cpp` | RAM de 4 KB, leitura via `std::span`, escrita com checagem de limite, carregamento de ROM e fonte em `0x050` |
| `Registers` | `include/registers.hpp` | Registradores `V0`–`VF`, `PC` (inicia em `0x200`), `I`, `DT`, `ST`, `SP` e pilha de 16 níveis |
| `CPU` | `include/cpu.hpp`, `src/cpu.cpp`, `src/opcodes.cpp` | `fetch()`, `execute(opcode)` e `tickTimers()` |
| `Display` | `include/display.hpp`, `src/display.cpp` | Framebuffer 64×32, desenho XOR de sprites (`drawSprite`) e renderização Raylib (`render`) |
| `Keypad` | `include/keypad.hpp`, `src/keypad.cpp` | Leitura de 16 teclas via Raylib, debounce e carregamento/salvamento de mapeamento (`loadConfig`/`saveConfig`) |
| `Cheat` | `include/cheat.hpp`, `src/cheat.cpp` | Overlay de depuração (`F1`), navegação/edição de endereços e carregamento de patches via arquivo (`loadFromFile`) |

### Fluxo de Execução (`src/main.cpp`)

```text
main()
 ├── Carrega ROM em 0x200 (argv[1]) e fonte em 0x050
 ├── Inicializa janela Raylib 640×320 @ 60 FPS
 ├── Carrega keypad_config opcional (argv[3])
 ├── Carrega cheat_file opcional (argv[2])
 └── Loop principal:
      ├── F1 alterna modo Cheat/Debug
      ├── Se Cheat ativo: processa ← / → / + / = / - e renderiza overlay
      └── Caso contrário:
           1. keypad.poll()
           2. Executa até 10 ciclos cpu.execute(cpu.fetch())
           3. cpu.tickTimers()
           4. display.render()
```

---

## Tecnologias Utilizadas

- **C++20** (`std::span`, `std::format`, `std::array`, `std::chrono`)
- **CMake** (`>= 3.14`), com `CMAKE_EXPORT_COMPILE_COMMANDS ON` e flags `-Wall -Wextra -Wpedantic`
- **Raylib** (janela, entrada de teclado e renderização 2D)

---

## Instalação e Compilação

### Pré-requisitos

- **CMake** `>= 3.14`
- **Compilador C++20** com suporte a `<format>` (GCC 13+, Clang 14+/17+ com libc++ ou MSVC 2019+)
- **Raylib** instalada com arquivos de desenvolvimento (`find_package(raylib REQUIRED)`)

### Dependências (exemplos)

```bash
# Ubuntu / Debian
sudo apt-get install libraylib-dev

# Arch Linux
sudo pacman -S raylib

# macOS (Homebrew)
brew install raylib
```

### Clonar e compilar

```bash
git clone https://github.com/CRANIUNS/my-chip8-emulator.git
cd my-chip8-emulator

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Conforme `CMAKE_RUNTIME_OUTPUT_DIRECTORY` em `CMakeLists.txt`, o executável é gerado em:

```text
./build/bin/chip8
```

---

## Configuração

Este projeto **não utiliza variáveis de ambiente** nem arquivos `.env`. Toda configuração é feita via argumentos de linha de comando e arquivos de texto opcionais.

### Arquivo de cheats (`cheat_file` — opcional)

Formato: `<endereco> <valor>` (um par por linha; aceita hexadecimal `0x...` ou decimal; linhas vazias ou iniciadas com `#` são ignoradas). Os bytes são escritos diretamente na RAM após o carregamento da ROM.

```text
# Exemplo: escreve um byte no endereço 0x200
0x200 0x12
0x300 255
```

### Arquivo de mapeamento de teclado (`keypad_config` — opcional)

Formato: `<chip8_key> <raylib_key_code>` (`chip8_key` de `0x0` a `0xF`; códigos Raylib conforme `raylib.h`).

```text
# Ordem de índices conforme Keypad::DEFAULT_MAP em src/keypad.cpp
# Exemplo (parcial):
0x0 49   # KEY_ONE
0x4 81   # KEY_Q
0x8 65   # KEY_A
0xC 90   # KEY_Z
```

---

## Execução e Exemplos

### Sintaxe

```bash
./build/bin/chip8 <arquivo_rom> [cheat_file] [keypad_config]
```

> **Nota:** o repositório não inclui binários `.ch8` de terceiros. Consulte [`roms/README.md`](roms/README.md) para obter ROMs de teste públicas.

### Exemplos

```bash
# Executar apenas uma ROM
./build/bin/chip8 roms/1-chip8-logo.ch8

# Executar ROM com arquivo de cheats
./build/bin/chip8 roms/minha-rom.ch8 cheats.txt

# Executar ROM com mapeamento de teclado customizado (pulando cheat_file)
./build/bin/chip8 roms/minha-rom.ch8 "" keypad.cfg

# Executar ROM com cheats e teclado customizado
./build/bin/chip8 roms/minha-rom.ch8 cheats.txt keypad.cfg
```

### Controles padrão (`Keypad::DEFAULT_MAP` em `src/keypad.cpp`)

O array `DEFAULT_MAP` mapeia sequencialmente os índices `0x0`–`0xF` para as teclas físicas abaixo:

```text
Tecla física   -> Índice no DEFAULT_MAP
1 2 3 4        -> 0x0 0x1 0x2 0x3
Q W E R        -> 0x4 0x5 0x6 0x7
A S D F        -> 0x8 0x9 0xA 0xB
Z X C V        -> 0xC 0xD 0xE 0xF
```

- **`ESC`**: encerra o emulador.
- **`F1`**: ativa/desativa o modo Cheat/Debug.
- **No modo Cheat/Debug (`src/main.cpp`):** `←` / `→` navegam pelos endereços de memória, `+` / `=` incrementam e `-` decrementam o byte selecionado.

---

## Testes e Validação

Atualmente o projeto **não possui suíte de testes unitários automatizados** nem pipeline de CI/CD.

A validação disponível consiste em:

1. Compilação limpa via CMake com `-Wall -Wextra -Wpedantic`.
2. Verificação básica de CLI sem interface gráfica (executar `./build/bin/chip8` sem argumentos ou com ROM inexistente deve retornar código de saída `1` com mensagem de erro).
3. Execução manual com ROMs de teste obtidas externamente (veja [`roms/README.md`](roms/README.md)), como a suíte [`Timendus/chip8-test-suite`](https://github.com/Timendus/chip8-test-suite).

---

## Estrutura do Projeto

```text
my-chip8-emulator/
├── include/
│   ├── cheat.hpp
│   ├── cpu.hpp
│   ├── display.hpp
│   ├── keypad.hpp
│   ├── memory.hpp
│   └── registers.hpp
├── roms/
│   └── README.md
├── src/
│   ├── cheat.cpp
│   ├── cpu.cpp
│   ├── display.cpp
│   ├── keypad.cpp
│   ├── main.cpp
│   ├── memory.cpp
│   ├── opcodes.cpp
│   └── registers.cpp
├── .gitignore
├── CMakeLists.txt
├── LICENSE
├── NOTICE
└── README.md
```

---

## Estado Atual e Limitações Conhecidas

Projeto funcional em estágio educacional/inicial (`v1.0.0`). Limitações conhecidas observadas diretamente no código:

- **Sem áudio:** o registrador `ST` (Sound Timer) é decrementado a 60 Hz, mas ainda não há geração de som.
- **Convenções fixas de opcodes:** `0NNN` é ignorado; `8XY6`/`8XYE` operam diretamente sobre `VX`; `FX55`/`FX65` não incrementam `I`; `FX1E` não atualiza `VF`; `DXYN` faz clipping nas bordas em vez de wrap-around.
- **Mapeamento de teclas (`src/keypad.cpp`):** `Keypad::DEFAULT_MAP` atribui os índices sequencialmente (`0x0`–`0xF`), diferindo dos comentários inline que descrevem o layout clássico (`1 2 3 C`, `4 5 6 D`, `7 8 9 E`, `A 0 B F`). Além disso, `Keypad::isPressed()` retorna `true` apenas durante os primeiros 50 ms após a mudança de estado da tecla (`now - lastChange[key] < KEY_DEBOUNCE`).
- **Modo Cheat (`src/cheat.cpp` / `src/main.cpp`):** o texto do overlay menciona `[ENTER] Set`, mas apenas `F1`, `←`, `→`, `+`/`=` e `-` estão vinculados no loop principal.
- **Arquivo redundante:** `src/registers.cpp` contém uma cópia da definição de `struct Registers` já presente em `include/registers.hpp` (sem impacto na linkagem atual).
- **Entrada `cheat_file`:** `Cheat::loadFromFile()` não captura exceções caso o arquivo possua tokens não numéricos.

---

## Licença

Este projeto é distribuído sob a **PolyForm Noncommercial License 1.0.0** (`PolyForm-Noncommercial-1.0.0`) — consulte os arquivos [`LICENSE`](LICENSE) e [`NOTICE`](NOTICE) para o texto integral.

- **Permitido gratuitamente (uso não comercial):** usar, estudar, copiar, modificar, criar trabalhos derivados e redistribuir para fins não comerciais (uso pessoal, estudo, pesquisa, hobby, instituições educacionais, organizações sem fins lucrativos ou órgãos públicos), mantendo os termos da licença e o aviso obrigatório (`Required Notice`).
- **Uso comercial:** proibido sem autorização prévia. Qualquer uso comercial ou monetização requer permissão explícita e licença comercial concedida por **CRANIUNS**.
- **Nota:** trata-se de uma licença *source-available* (não classificada como Open Source pela OSI justamente por restringir uso comercial).

```text
Required Notice: Copyright (c) 2026 CRANIUNS (https://github.com/CRANIUNS)
```

---

## Referências e Créditos

- [Cowgod's Chip-8 Technical Reference](https://devernay.free.fr/hacks/chip8/C8TECH10.HTM)
- [Raylib](https://www.raylib.com/)
- [Timendus/chip8-test-suite](https://github.com/Timendus/chip8-test-suite) (referência externa de testes — GPL-3.0, não incluída neste repositório)
- [John Earnest — Octo / CHIP-8 Archive](https://github.com/JohnEarnest/Octo)