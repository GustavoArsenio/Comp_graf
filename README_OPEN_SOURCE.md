# Comp_graf - Trabalho de Computação Gráfica (C/C++ + GLUT)

**Status:** Projeto universitário clássico | **Tecnologia:** C/C++, OpenGL via GLUT 3.7  
**Plataforma:** Windows | **IDE:** Code::Blocks 20.03 com GCC

---

## 📚 Sobre este Projeto

Este repositório contém implementações em C/C++ usando a biblioteca GLUT (OpenGL Utility Toolkit) para projetos de computação gráfica acadêmicos. O projeto foi desenvolvido utilizando o ambiente integrado Code::Blocks 20.03 no Windows.

> ⚠️ **Importante:** Este é um projeto acadêmico legado. A estrutura mantém compatibilidade com GLUT 3.7, que é a versão mais estável para OpenGL na era moderna (após a depreciação do GLUT por parte da Khronos Group).

---

## 📁 Estrutura de Diretórios

```
Comp_graf/
├── .git/                     # Controle de versão
├── .gitignore                # Arquivos ignorados pelo Git
├── AGENTS.md                 # Instruções para assistentes de IA
├── README_OPEN_SOURCE.md     # Este arquivo
├── README.md                 # Documentação original
├── glu/                      # Biblioteca GLUT (leitura só - não modificar)
│   ├── include/GL/          # Headers do GLUT
│   ├── lib/glut32.lib       # Library para linking
│   └── bin/glut32.dll       # DLL para execução no Windows
├── Arquivos do Professor/    # Referências acadêmicas (leitura só)
│   ├── glu-20180915T191907Z-001/     # Backup histórico do GLUT
│   └── snowman/             # Demos de referência fornecidas
├── Testes/                   # Projetos ativos para experimentação
│   ├── Snowman/             # Projeto 3D: Homem de neve (Snowman)
│   └── teste/               # Projeto: Lista encadeada + obstáculos
├── Passo a passo - *.zip     # Backups históricos (não tocar)
└── Tai_essa_porra/           # Material do professor (leitura só)
    └── Nova pasta/          # Códigos de referência fornecidos
```

---

## 🛠️ Configuração para Uso

### Pré-requisitos

1. **Code::Blocks 20.03** com GCC MinGW
   - Download: https://www.fosshub.com/Code-Blocks.html
   
2. **GLUT Bundle incluído** no diretório `glu/`
   - Não é necessário instalar GLUT separadamente

### Importando o Projeto em Code::Blocks

1. Abra o Code::Blocks 20.03
2. `File → Open → Project` (ou F10)
3. Navegue até a pasta `Testes/Snowman/` ou `Testes/teste/`
4. Selezione o arquivo `.cbp` correspondente:
   - `Snowman.cbp` para o projeto 3D
   - `teste.cbp` para lista encadeada + obstáculos

5. Clique em "Open" e aguarde a importação

### Build & Run

- **F10:** Build & Run (compilação e execução)
- **F9:** Apenas compilar sem executar
- Para problemas de linking, verifique se `glu/bin/glut32.dll` está na mesma pasta do executável

---

## 🧪 Testes Disponíveis

### Projeto: Snowman (_Homem de Neve_)

Um modelo 3D rotativo de um snowman com controles de câmera WASD e rotação do mouse.

**Arquivos:**
- `main.cpp` - Implementação principal com callbacks GLUT
- `mainSnowman.cpp` - Código adicional para o modelo 3D
- `Snowman.cbp` - Projeto Code::Blocks

**Controles:**
- **WASD:** Mover câmera em eixos X/Z
- **Mouse:** Rotação do modelo 3D
- **ESC/Teclado numérico:** Alternar entre wireframe e shaded

### Projeto: teste (_Lista Encadeada com Obstáculos_)

Implementação da estrutura de dados lista encadeada integrada a uma cena OpenGL com colisões simples.

**Arquivos:**
- `main.cpp` - Implementação principal
- `lista.c` / `lista.h` - Estrutura da lista encadeada
- `teste.cbp` - Projeto Code::Blocks
- `tijolos.bmp`, `tijolos2.jpg` - Texturas de exemplo

**Funcionalidades:**
- Movimentação em espaço 2D/3D
- Detecção básica de colisões
- Renderização com texturas

---

## 📝 Convênções de Codificação

- **Indentação:** 4 espaços (padrão Code::Blocks)
- **Nomes:** camelCase para variáveis, PascalCase para classes
- **Includes:** Proteção contra múltiplos includes via `#ifdef`
- **GLUT Portability:** `#ifdef __APPLE__` para compatibilidade cross-platform

---

## 📦 Build System

Este projeto não utiliza Makefiles ou CMake. A compilação é feita diretamente pelo Code::Blocks através dos arquivos `.cbp`.

### Arquivos Gerados (não versionar):
- `bin/Debug/*` - Executáveis compilados
- `*.o`, `*.obj` - Objetos intermediários
- `.depend`, `.layout` - Metadados de build do Code::Blocks

---

## 🧹 Limpeza & Manutenção

Para limpar arquivos binários antes de commit:

```bash
# Remove executáveis compilados (mantém DLLs necessárias)
rm -rf bin/Debug/*
rm *.o obj/*.obj

# Mantenha DLL GLUT
mv glu/bin/glut32.dll .  # Se necessário para execução fora do projeto
```

Para limpar histórico de commits com mensagens inadequadas, use:

```bash
git filter-branch --env-filter '
export COMMIT_SUBJECTS=$(echo "$GIT_COMMITTER_DATE")
# Personalizar mensagem se necessário' --tag-name-filter cat -- --all
```

---

## 🌐 OpenSource Considerations

Este projeto **NÃO É** OpenSource no sentido tradicional. É material acadêmico protegido por direitos autorais da instituição educativa.

No entanto, o código pode ser redistribuído para fins educativos com:
- Atribuição à instituição original
- Declaração de finalidade educacional
- Preservação dos avisos de copyright do GLUT

---

## 📜 Licença

Copyright © Instituição Educativa 2020. Todos os direitos reservados para código de referência fornecido pelo professor. Código desenvolvido pelo aluno pode ser redistribuído sob licença MIT ou similar para fins educacionais.

---

## 🐛 Troubleshooting

### Problema: "glut32.dll was not found"
**Solução:** Copie `glu/bin/glut32.dll` para a pasta do executável `.exe`

### Problema: Link error LNK1120
**Causa:** Arquivos `.cpp` ausentes ou com erros de compilação  
**Solução:** Verifique se todos os arquivos estão presentes e sem erros de sintaxe C++

### Problema: "could not find symbol"
**Causa:** Erro em função GLUT não declarada  
**Solução:** Adicione `#include <windows.h>` antes dos includes do GLUT

---

## 📞 Contato

Para dúvidas sobre o projeto ou reportar issues, entre em contato com:
- Desenvolvedor principal
- Professor responsável pela disciplina de Computação Gráfica

---

*Última atualização:* 7 de dezembro de 2026 (há 6 anos desde o início do projeto)  
*Versão GLUT:* 3.7 (Windows-specific build)  
*IDE Recomendada:* Code::Blocks 20.03 com GCC MinGW
