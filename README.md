# Trabalho de Computação Gráfica - C/C++ + GLUT

## 📚 Sobre este Projeto

Projetos acadêmicos de computação gráfica desenvolvidos em **C/C++** utilizando a biblioteca **GLUT 3.7** para OpenGL na plataforma Windows. O desenvolvimento foi realizado no ambiente integrado **Code::Blocks 20.03 com GCC MinGW**.

> ⚠️ **Importante:** GLUT é uma biblioteca descontinuada pela Khronos Group, mas ainda amplamente utilizada em contextos educacionais e projetos simples onde OpenGL puro parece excessivo.

---

## 📁 Estrutura de Diretórios

```
Comp_graf/
├── glu/                      # Biblioteca GLUT (⚠️ NUNCA MODIFICAR)
│   ├── include/GL/glut.h    # Headers do GLUT
│   ├── lib/glut32.lib       # Library para linking
│   └── bin/glut32.dll       # DLL necessária para execução no Windows
├── Arquivos do Professor/   # Material de referência (⚠️ LEITURA SÓ)
│   ├── glu-20180915T191907Z-001/  # Backup histórico do GLUT
│   └── snowman/             # Demos acadêmicas fornecidas
├── Testes/                   # ⚙️ Projetos ativos para experimentação
│   ├── Snowman/            # Projeto 3D: Homem de Neve
│   └── teste/              # Lista encadeada + obstáculos
├── Tai_essa_porra/          # Material fornecido pelo professor (⚠️ LEITURA SÓ)
└── Passo a passo - *.zip    # Backups históricos (não modificar)
```

---

## 🛠️ Configuração Inicial

### 1. Pré-requisitos

- [Code::Blocks 20.03](https://www.fosshub.com/Code-Blocks.html) instalado no Windows
- GCC MinGW incluido no instalador do Code::Blocks
- Pasta `glu/` intacta (não alterar arquivos aqui!)

### 2. Importando em Code::Blocks

1. Abra o Code::Blocks → File → Open Project
2. Navegue até `Testes/Snowman/Snowman.cbp` ou `Testes/teste/teste.cbp`
3. Clique em "Open" e aguarde a importação

### 3. Build & Execução

- **F10:** Compilar e executar (Build → Run)
- **F9:** Apenas compilar sem executar
- ⚠️ Se receber erro de linking, verifique se `glu/bin/glut32.dll` está na mesma pasta do `.exe`

---

## 🧪 Projetos Disponíveis

### Projeto: Snowman (Homem de Neve 3D)

Implementação de modelo 3D rotativo com controles de câmera e movimentação WASD.

- `main.cpp` - Implementação principal
- `mainSnowman.cpp` - Código adicional do modelo
- `Snowman.cbp` - Arquivo de projeto Code::Blocks

### Projeto: teste (Lista Encadeada + Obstáculos)

Estrutura de dados lista encadeada integrada a uma cena OpenGL simples.

- `main.cpp` - Implementação principal
- `lista.c` / `lista.h` - Estrutura da lista
- `teste.cbp` - Arquivo de projeto
- Texturas: `tijolos.bmp`, `tijolos2.jpg`

---

## 📝 Convênções de Codificação

- **Indentação:** 4 espaços (padrão Code::Blocks)
- **Campos:** camelCase para variáveis, PascalCase para classes
- **Portabilidade GLUT:** `#ifdef __APPLE__` quando necessário
- **Includes:** Proteção contra múltiplos includes via `#ifndef`

---

## 🧹 Limpeza Regular

### Remover arquivos binários antes de commit:

```bash
# Arquivos que podem ser removidos
bin/Debug/*      # Executáveis compilados
*.o              # Objetos intermediários
obj/             # Pastas de objeto
*.depend         # Metadados de build (a menos que .cbp mudou)
*.layout         # Metadados de layout (a menos que .cbp mudou)

# NUNCA remover
glu/bin/glut32.dll    # DLL necessária para execução
Passo a passo - *.zip  # Backups históricos
```

### Arquivos gerados automaticamente pelo GitIGNORE:
- Verifique `.gitignore` para lista completa de arquivos não versionados

---

## 📦 Sobre GLUT

GLUT (OpenGL Utility Toolkit) é uma biblioteca antiga para facilitar acesso ao OpenGL. Embora descontinuada, ainda funciona em Windows com esta DLL específica.

**Nota importante:** Em Linux/macOS modernos, use GLFW ou SDL2 para novos projetos. Este projeto mantém GLUT por requisitos acadêmicos.

---

## 📜 Licença & Uso Educativo

Este material é protegido por direitos autorais da instituição educativa original. Pode ser redistribuído para fins educacionais com atribuição adequada à instituição e preservação dos avisos de copyright do GLUT.

---

*Desenvolvido para a disciplina de Computação Gráfica*  
*Última atualização: Dezembro 2026 (projeto iniciado ~2020)*
