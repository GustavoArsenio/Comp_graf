# Plano de implementação restante

Estado atual: reestruturação open source concluída (HEAD `dcd198b` em `master`),
working tree limpo. Restam as etapas abaixo.

## 1. Verificação de compilação (exploração do projeto)

Sem instalar nada novo — apenas gcc 13.3.0 já presente no WSL Ubuntu.

- [ ] Criar stub `/tmp/gl-expl/GL/glu.h` (o `glut.h` incluído em
      `third_party/glut/include` exige `<GL/glu.h>`, ausente no sistema).
      Declarar apenas as funções `glu*` realmente usadas nos fontes
      (`grep -n "glu" projects/**`). Manter o stub `windows.h` já existente.
- [ ] Compilar todos os fontes ativos com `-c` (checagem de sintaxe; sem GLUT
      para linkar/rodar):
      - `projects/teste/main.cpp`
      - `projects/teste/lista.c`
      - `projects/Snowman/mainSnowman.cpp`
      - `projects/Snowman/main.cpp`
      Comando base:
      `gcc -c <arquivo> -I/tmp/gl-expl -Ithird_party/glut/include -Wall -o /tmp/expl-out/<nome>.o`
- [ ] Registrar no commit/PR quais arquivos compilaram e com quais avisos.

## 2. Limpeza de temporários abandonados

- [ ] Remover `/tmp/mingw-debs` e `/tmp/mingw-root` (downloads de pacotes
      mingw abortados a pedido do usuário; não serão usados).

## 3. Decisões pendentes do usuário (não executar sem aprovação)

- [ ] Branch `develop`: contém 3 commits não mesclados (projeto "boneco"
      com música via `PlaySound` + song.mp3/song.wav). Decidir: mesclar,
      arquivar ou manter como está.
- [ ] Force-push de `master` para `origin/master` (histórico foi reescrito;
      backup local em `backup/historico-original-2026-12`). Só com
      aprovação explícita.
- [ ] Licença MIT (`LICENSE`, autor Gustavo Arsenio): confirmar ou alterar.

## 4. Execução real (opcional, requer ambiente externo)

Sem GLUT instalável no sandbox atual. Alternativas futuras:

- Windows: abrir os `.cbp` no Code::Blocks 20.03 + MinGW e copiar
  `third_party/glut/bin/glut32.dll` ao lado do `.exe`.
- Linux: freeglut via `apt` (requer senha do usuário; não fazer sem pedido).
- Compilar nativamente só é possível após o passo 1 (stubs) e ainda assim
  sem link final, pois falta a GLUT.

## 5. Fatos já estabelecidos (referência)

- Todo o código é C/C++ (6 .cpp, 3 .h, 1 .c + GLUT 3.7). **ASDF não é usado**
  (era um esquecimento do usuário; o build é `.cbp` + MinGW no Windows).
- Os zips em `docs/tutoriais/` contêm apenas páginas .mht de tutoriais de
  2020 — nada a executar.
- Palavrão: só o antigo nome de pasta `Tai_essa_porra` → renomeado para
  `archive/`; nenhum nos códigos ou mensagens de commit.
- `lista.c`/`lista.h` são experimento legado (não compilados pelo
  `teste.cbp`; a struct LISTA está dentro de `main.cpp`).
- Arquivos-fonte estão em Windows-1252/latin-1: editar com round-trip
  latin-1 via python3, nunca reescrever o arquivo inteiro.

## Restrições permanentes

- Não baixar pacotes novos; usar apenas o gcc do sistema (decisão do usuário).
- Não tocar em `third_party/glut/`, `references/`, `docs/tutoriais/`,
  `archive/` nem reescrever histórico publicado sem aprovação.
