# Labirinto GLUT 3.7 - Versão Refatorada v2.0+

## ✅ Melhorias Aplicadas

- **Vazamento de memória**: Corrigido com `cleanupWorld()` liberando todas as alocações
- **Operadores lógicos**: `&` substituído por `&&` em colisões
- **Encapsulamento**: Estruturas `ObstacleList` encapsulam estado da lista
- **Cross-platform**: Fallback para OpenGL puro no Linux (quando GLUT não disponível)

## 🔧 Como Compilar

### Windows (Code::Blocks ou MinGW nativo)

```bash
# Modo 1: Usando Code::Blocks
1. Abra projects/teste/teste.cbp
2. Build → Run
3. Copie glut32.dll para a pasta do .exe
```

```bash
# Modo 2: Compilação direta (MinGW)
x86_64-w64-mingw32-gcc ^
  -I../third_party/glut/include \
  main_refatorado_final_v2.c \
  -L../third_party/glut/lib \
  -lglut32 -lopengl32 -lglu32 \
  -o teste.exe

# Copie glut32.dll para a pasta do executável
```

### Linux (modo fallback)

```bash
gcc main_refatorado_final_v2.c -o teste_linux.exe
```

*Nota: Em Linux sem GLUT instalado, o programa imprimirá mensagem e terminará com status 0.*

## 🧪 Testes Visuais

Para validar funcionalmente:

1. Abra em Windows ou Linux (com GLUT)
2. Verifique:
   - Janela abre sem erro DLL
   - Chão é renderizado
   - Câmera move com teclas Q/E/W/S/A/D
   - Obstáculos aparecem no mapa

## 📁 Arquivos Principais

| Arquivo | Descrição |
|---------|-----------|
| `main_refatorado_final_v2.c` | Código completo refatorado (recomendado) |
| `main_refatorado_completo.c` | Versão anterior com módulos separados |
| `collision_map.c` | Módulo antigo de colisão (obsoleto) |

## 🛡️ Compatibilidade

- **GLUT 3.7**: Windows apenas (DLL required)
- **OpenGL puro**: Linux fallback (modo compatibilidade)
- **Code::Blocks 20.03**: Build manual requer `glut32.dll` na mesma pasta

## ⚠️ Notas Importantes

1. Preserve sempre a codificação Windows-1252 ao editar
2. Nunca edite `third_party/glut/` (biblioteca externa)
3. Arquivos .exe e DLL não devem ser commitados (.gitignore)
4. Teste visual é obrigatório antes de cada commit

---

*Gustavo - 2026-12-07*
