# História do projeto

## O que é este repositório?

Trabalho da disciplina de **Computação Gráfica** (2020), escrito em **C/C++** com
**GLUT 3.7** para Windows (Code::Blocks + MinGW). O objetivo era uma cena 3D
interativa com:

- câmera em primeira pessoa controlada pelo teclado;
- detecção de colisão contra obstáculos;
- texturas (parede de tijolos);
- estrutura de dados (lista encadeada) usada para posicionar os obstáculos;
- minimapa em janela secundária.

## Linha do tempo (histórico original)

| Data | Evento |
| ------ | -------- |
| 2020-05-28 | Início: arquivos do professor, GLUT 3.7 adicionado, movimento de câmera (frente/trás, lados, subir/descer) |
| 2020-05-29 | Tutoriais "Passo a passo" gravados (hoje em `docs/tutoriais/`) |
| 2020-05-30/31 | Ajustes de teclas conforme posição da câmera, testes com mouse, preparação para colisões; screenshots em `docs/media/` |
| 2020-06-07 | Primeiro merge (branch de texturas): colisão + textura |
| 2020-06-17 | Testes de colisão; resolução de conflitos de merge |
| 2020-06-20 | Colisão também no eixo Y; comando `I` (início do mapa); texturas |
| 2020-06-21 | Último commit original do `master`: minimapa, carga de texturas e ajustes de câmera |
| 2020-06 (branch `develop`) | Projeto trocado pelo "boneco" (movimento de corrida), comando `K` de reset e música de abertura |
| 2026-12-07 | Retomada após 6 anos: limpeza de artefatos, correção de caminhos absolutos, reestruturação open source e reescrita de mensagens de commit |

## Estado dos branches (dez/2026)

- **`master`** — versão mais completa do mapa: colisões XYZ, minimapa, texturas,
  presets de câmera (`I`/`O`/`P`/`K`).
- **`origin/master`** — branch padrão do GitHub, confirmada em 2026-12-08.
- **`origin/develop`** — atualizada em 2026-12-08 para a versão retomada do projeto.
  A versão antiga do "boneco + música" foi substituída nessa atualização.
- Commits feitos apenas em `develop` não aparecem no gráfico de contribuições do GitHub
  enquanto essa branch não for a padrão ou os commits não chegarem à branch padrão.

## O que mudou na limpeza de 2026-12

- Removidos `obj/`, `bin/Debug/`, `.depend` e `.layout` (artefatos de build de 2020)
  e o backup `Tai_essa_porra.rar` (redundante — conteúdo já extraído).
- Corrigidos caminhos absolutos obsoletos no código (texturas com paths de
  `C:\Users\...` e `D:\projetos_git\...`) e nos `.cbp` (apontavam para a máquina antiga).
- Pasta `Tai_essa_porra/` renomeada para `archive/` (nome impróprio; o snapshot
  histórico foi preservado como `archive/Codigo_ate_aqui_2020.txt`).
- Estrutura movida para o padrão open source: `projects/`, `third_party/`,
  `references/`, `docs/`, `archive/`.
- Mensagens de commit imprecisas reescritas (ex.: "Não sei dizer o que mudou mas nada
  esta igual" → descrição real do conteúdo).
- `README.md` único (o `README_OPEN_SOURCE.md` redundante foi absorvido e removido);
  `LICENSE` MIT adicionada; `AGENTS.md` atualizado.

## Armadilhas conhecidas

- Comentários do código em Windows-1252/latin-1 (acentos podem aparecer corrompidos
  em editores UTF-8 — cosmético, não afeta compilação).
- `lista.c`/`lista.h` não são compilados pelo `.cbp`; o struct `LISTA` vive no
  `main.cpp`. Mantidos como registro do experimento original.
- O snapshot histórico pode conter código de música com `PlaySound` de `windows.h` — não portável.
- `glut32.dll` precisa estar ao lado do `.exe` (ou no PATH) para executar no Windows.
