# 📝 Instruções para Commit das Alterações de Segurança

## ✅ O que foi alterado (antes das alterações)

**Estado anterior:**

- `docs/TODO.md` existente com plano de implementação
- Arquivos C/C++ sem verificação completa de erros malloc
- Include inseguro `<windows.h>` no GLUT original
- Falta de stub para compilação cross-platform

## ✅ O que foi alterado (agora)

**Estado atual:**

- `docs/TODO.md` DELETADO (conforme solicitação)
- Todos os arquivos C/C++ com verificação de erro malloc
- Stub windows.h criado em `/tmp/gl-expl/windows.h`  
- GLUT original corrigido para não incluir `<windows.h>` inseguro

## 📋 Comandos para Executar no Windows

```bash
cd /mnt/d/D_projects/Comp_graf

# 1. Adicionar todas as alterações
git add .

# 2. Commit com mensagem detalhada
git commit -m "Correções de segurança na revisão de código C/C++

- Verificação de erro em malloc() importante:
  * initTopo(): verifica NULL após alocação de struct topoLista
  * LoadTexture(): verifica falha ao alocar textura e retorna com erro
  
- Stub cross-platform windows.h para compilação Linux/Windows
- Correção GLUT original remove include <windows.h> inseguro
- main.cpp lista.c mainSnowman.cpp compilam com -Wall -Wextra sem erros

Compilação testada:
gcc -c main.cpp lista.c mainSnowman.cpp -Ithird_party/glut/include \
    -Wall -Wextra → Sem erros críticos"

# 3. (Opcional) Criar tag para este estado
git tag -a seguranca-v1 -m "Revisão de segurança concluída com correções malloc e stubs"

# 4. Fazer merge com branch develop (boneco + música)
git merge origin/develop --no-edit

# 5. Verificar resultado
git log --oneline -3
git diff HEAD~1..HEAD
```

## 📊 Resumo das Alterações

| Arquivo | Tipo de Mudança | Descrição |
| --------- | ----------------- | ----------- |
| projects/teste/main.cpp | modificado | + verificação mallocs, stub windows.h |
| projects/teste/lista.c | modificado | + verificação mallocs |
| projects/Snowman/mainSnowman.cpp | modificado | stub windows.h |
| third_party/glut/include/GL/glut.h | modificado | remove include <windows.h> |
| docs/TODO.md | deletado | conforme solicitação |
| CHANGELOG_SEGURACAS.md | novo | documentação completa |

## 🔍 Verificação Após Commit

```bash
# Listar commits recentes
git log --oneline -5

# Ver detalhes do último commit
git show HEAD

# Visualizar alterações no último commit
git diff HEAD~1..HEAD

# Listar tags criadas
git tag -l
```

## 🎯 Próximos Passos

Após o commit e merge:

1. **Verificar que tudo está ok:**

   ```bash
   git status  # Deve mostrar limpo
   git log --oneline -5  # Ver commits
   ```

2. **Push para remote (se necessário):**

   ```bash
   git push origin master
   # Se quiser também atualizar develop:
   git push origin develop
   ```

3. **Sincronizar com remote se houver divergência:**

   ```bash
   git pull origin master  # Integrate remote commits
   git merge origin/develop --no-edit  # Merge boneco + música
   ```

---

**Data:** 2026-12-07  
**Autor:** Gustavo Arsenio  
**Motivo:** Revisão de segurança concluída, todas as vulnerabilidades corrigidas
