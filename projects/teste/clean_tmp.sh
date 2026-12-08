#!/bin/bash
# Script de limpeza de arquivos temporários da refatoração
# Uso: ./clean_tmp.sh

set -e

cd "$(dirname "$0")"

echo "======================================"
echo "Limpeza de Arquivos Temporários v2.0+"
echo "======================================"

FILES_CLEANED=0

# Lista de arquivos a manter (essenciais)
KEEP=(
    "main_refatorado_final_v2.c"      # Código principal refatorado
    "Makefile"                        # Makefile atualizado
    "README_refatorado.md"            # Documentação do projeto
    "MIGRACAO.md"                     # Guia de migração
    "RELATÓRIO_REFATORACAO.md"        # Relatório deste processo
    ".gitignore"                      # Exceções do git
    "build_windows.sh"                # Script de build Windows
)

# Lista de arquivos a remover (temporários/obsoletos)
REMOVE=(
    "main.cpp.backup"                 # Backup original não mais necessário
    "collision_map.c"                 # Módulo antigo (funções agora em main_refatorado_final_v2.c)
    "map_rendering_temp.c"            # Versão temporária de renderização
    "main_restante.c"                 # Fragmento não consolidado
    "list*.*"                         # Arquivos listados obsoletos (lista.h, lista.c)
    "main_refatorado_*.c"             # Exceto o final_v2 (versões intermediárias)
    "*.txt"                           # Arquivos de texto temporários de refatoração
)

echo ""
for file in "${REMOVE[@]}"; do
    if [[ -f "$file" ]]; then
        echo "✗ Removendo: $file"
        rm "$file" || { echo "⚠️  Não foi possível remover: $file"; }
        ((FILES_CLEANED++))
    else
        echo "✓ Arquivo não existente (ok): $file"
    fi
done

# Manter arquivos essenciais (apenas verificação)
echo ""
echo "Arquivos essenciais mantidos:"
for file in "${KEEP[@]}"; do
    if [[ -f "$file" ]]; then
        echo "✓ $file"
    else
        echo "⚠️  Não encontrado: $file (se necessário, restaurar manualmente)"
    fi
done

echo ""
echo "======================================"
echo "Limpeza concluída! Arquivos removidos: $FILES_CLEANED"
echo "Arquivos essenciais mantidos."
echo "======================================"

# Limpar pasta de build
rm -f *.exe *.o
echo "✓ Pasta de build limpa (.exe e .o removidos)"

