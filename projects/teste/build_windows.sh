#!/bin/bash
# Script de build para Windows (MinGW)
# Uso: ./build_windows.sh

set -e

echo "======================================"
echo "Build Labirinto GLUT 3.7 - Windows"
echo "======================================"

SRC="main_refatorado_final_v2.c"
OUTPUT="teste.exe"
DLL_PATH="../third_party/glut/bin/glut32.dll"

# Verifica se o cross-compiler está disponível
if command -v x86_64-w64-mingw32-gcc &> /dev/null; then
    echo "Cross-compiler MinGW detectado..."
    
    # Compila para Windows
    x86_64-w64-mingw32-gcc \
        -I../third_party/glut/include \
        "$SRC" \
        -L../third_party/glut/lib \
        -lglut32 -lopengl32 -lglu32 \
        -o "$OUTPUT.exe" 2>&1 | grep -v "^$"
    
    if [ $? -eq 0 ]; then
        echo "✅ Compilação bem-sucedida!"
        
        # Copia DLL para a pasta do executável
        mkdir -p "$(dirname "$OUTPUT.exe")"
        cp "$DLL_PATH" "$(dirname "$OUTPUT.exe")/"
        echo "✅ glut32.dll copiado para $OUTPUT.exe"
        
        echo ""
        echo "======================================"
        echo "Arquivos gerados:"
        ls -la "$OUTPUT"*
        echo "======================================"
        echo "Execute: ./$OUTPUT.exe"
    else
        echo "❌ Erro na compilação. Verifique os logs acima."
        exit 1
    fi
else
    echo "⚠️  Cross-compiler x86_64-w64-mingw32-gcc não encontrado."
    echo ""
    echo "Para instalar o MinGW:"
    echo "1. Baixe https://www.mingw-w64.org/"
    echo "2. Instale o MSYS2 ou MinGW-native"
    echo "3. Adicione o binário ao PATH"
    exit 1
fi

