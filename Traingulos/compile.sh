#!/bin/bash


echo "======================================"
echo "Compilando projeto Triangulos..."
echo "======================================"

SRC_DIR="."
BUILD_DIR="bin/Debug"
OBJ_DIR="obj/Debug"

mkdir -p "$BUILD_DIR"
mkdir -p "$OBJ_DIR"

EXECUTABLE="$BUILD_DIR/Traingulos"

SOURCE="main.cpp"

CXX="g++"

CXXFLAGS="-Wall -std=c++11"

LIBS="-lglut -lGLU -lGL -lm"

echo "Compilando $SOURCE..."
$CXX $CXXFLAGS "$SRC_DIR/$SOURCE" -o "$EXECUTABLE" $LIBS

if [ $? -eq 0 ]; then
    echo ""
    echo "======================================"
    echo "✓ Compilação concluída com sucesso!"
    echo "======================================"
    echo "Executável gerado em: $EXECUTABLE"
    echo ""
    echo "Para executar o programa, use:"
    echo "  ./$EXECUTABLE"
    echo "  ou"
    echo "  ./compile.sh run"
    echo ""
else
    echo ""
    echo "======================================"
    echo "✗ Erro na compilação!"
    echo "======================================"
    exit 1
fi

if [ "$1" == "run" ]; then
    echo "Executando o programa..."
    echo "======================================"
    "$EXECUTABLE"
fi
