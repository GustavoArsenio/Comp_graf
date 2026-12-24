# Comp_graf — Trabalho de Computação Gráfica (C/C++ + GLUT)

Projetos acadêmicos de computação gráfica desenvolvidos em **C/C++** com a biblioteca
**GLUT 3.7** (OpenGL) para Windows, usando **Code::Blocks 20.03 + MinGW**.

> Projeto iniciado em maio/2020 como trabalho universitário; retomado e reestruturado
> em dezembro/2026. Linha do tempo completa em [docs/HISTORIA.md](docs/HISTORIA.md).

## Estrutura

```text
Comp_graf/
├── projects/                  # Projetos Code::Blocks (código vivo)
│   ├── Snowman/               # Homo de neve 3D com câmera livre
│   └── teste/                 # Mapa com colisões, texturas e minimapa
├── third_party/glut/          # GLUT 3.7 para Windows (NÃO modificar)
│   ├── include/GL/glut.h
│   ├── lib/glut32.lib
│   └── bin/glut32.dll         # Copiar ao lado do .exe para executar
├── references/                # Material do professor (somente leitura)
│   ├── CG_Aula_*.pdf          # Slides da disciplina
│   ├── glu-20180915T191907Z-001/  # Backup histórico do GLUT (2018) + zip original
│   └── snowman/               # Demo de referência do professor
├── docs/
│   ├── tutoriais/             # Tutoriais gravados (zips com páginas .mht)
│   ├── media/                 # Screenshots de 2020
│   └── HISTORIA.md            # Linha do tempo e estado dos branches
├── archive/                   # Snapshot de código de 2020 (histórico)
├── AGENTS.md                  # Instruções para assistentes de IA
└── LICENSE                    # MIT (código do aluno; ver "Licença" abaixo)
```

## Projetos

### projects/Snowman — Homo de neve 3D

Modelo 3D renderizado com GLUT e câmera em primeira pessoa.
O `.cbp` compila `mainSnowman.cpp`.

| Tecla | Ação |
| ------- | ------ |
| `Q` / `E` | Girar a câmera (esquerda/direita) |
| `W` / `S` | Andar para frente / trás |
| `A` / `D` | Deslocar lateralmente |
| `T` / `G` | Subir / descer |

### projects/teste — Mapa, colisões e minimapa

Cena com mapa texturizado (`tijolos.bmp`), detecção de colisão (eixos X, Y e Z),
minimapa em janela secundária e presets de câmera.
O `.cbp` compila `main.cpp`.

| Tecla | Ação |
| ------- | ------ |
| `Q` / `E` | Girar a câmera |
| `W` / `S` | Frente / trás |
| `H` / `B` | Olhar para cima / baixo |
| `Espaço` / `F` | Subir / descer |
| `I` / `O` / `P` | Início do mapa / fim do mapa / ponto aleatório |
| `K` | Resetar posição |

`lista.c`/`lista.h` são um experimento legado de lista encadeada (não compilado pelo
`.cbp`; o struct foi incorporado ao `main.cpp`) — mantidos como registro.

### Branch `develop`

Branch de desenvolvimento atualizada em dezembro/2026. O GitHub usa `master` como branch
padrão; commits apenas em `develop` não contam para o gráfico de contribuições até serem
incluídos em `master` (ou `develop` ser definida como padrão).

## Como compilar e executar (Windows)

1. Instale o [Code::Blocks 20.03](https://www.fosshub.com/Code-Blocks.html) (inclui MinGW).
2. Abra o `.cbp` do projeto em `projects/` (File → Open Project).
3. **Copie `third_party/glut/bin/glut32.dll` para a pasta do executável**
   (`projects/<proj>/bin/Debug/`) ou adicione `third_party/glut/bin` ao PATH —
   sem isso o Windows exibe "glut32.dll não foi encontrado".
4. Build & Run (Ctrl+F9 compila, Ctrl+F10 compila e executa).

Os `.cbp` usam caminhos **relativos** (`../../third_party/glut/...`): o repositório pode
ser clonado em qualquer pasta.

### Build cruzado Windows i686

Use o script único documentado em [Build CI (i686 Windows)](#build-ci-i686-windows).
O alvo é i686 porque a GLUT versionada contém DLL e import library PE32/i386; um
compilador x86-64 não é compatível com esses arquivos.

## Notas

- **GLUT** foi descontinuado pela Khronos, mas a GLUT 3.7 (Windows) ainda é usada em
  ensino. Para projetos novos, considere GLFW ou SDL2 + GLEW.
- Os projetos Code::Blocks continuam descritos pelos arquivos `.cbp`; o build CI i686
  usa o script Bash canônico abaixo para compilar as fontes ativas e validar arquitetura.
- Os arquivos de código têm encoding Windows-1252/latin-1 (comentários acentuados podem
  aparecer corrompidos em editores UTF-8 — é cosmético). Preserve o encoding ao editar.

## Licença

O código desenvolvido pelo aluno está sob [MIT](LICENSE). O material em `references/`
pertence ao professor/instituição e é mantido apenas como referência educacional, sem
licença de redistribuição.

## Build CI (i686 Windows)

Para build reproducible em CI usando toolchain i686:

```bash
# Script canônico de build
bash scripts/build-windows-i686.sh projects/teste/main.cpp build/windows-i686/teste.exe
bash scripts/build-windows-i686.sh projects/Snowman/mainSnowman.cpp build/windows-i686/Snowman.exe
```

O workflow GitHub Actions (.github/workflows/windows-i686.yml) compila ambos os projetos
usando MSYS2 MINGW32 e valida que os binários são PE32/i386.

Ao compilar `projects/teste/main.cpp`, o mesmo script compila e executa
`tests/bmp24_test.cpp` sem janela gráfica. A suíte testa o decodificador usado pelo
loader do mapa, incluindo conversão de pixels, orientação das linhas e rejeição de
arquivos inválidos.

**Nota**: O build CI prova apenas compilação/link e arquitetura, não runtime GUI ou
correção visual de texturas. A suíte BMP valida bytes e formato; a aparência da
textura em OpenGL continua não verificada.
