# 🔺 Glut-with-Triangles

Projeto de análise de performance de renderização OpenGL com GLUT, desenvolvido para demonstrar e medir o impacto de diferentes configurações de renderização (textura, iluminação) no desempenho gráfico.

## 📋 Descrição

Este projeto implementa um sistema de renderização de triângulos animados usando OpenGL/GLUT, com capacidade de benchmark automático para medir o desempenho (FPS) em função da quantidade de triângulos renderizados. O sistema permite alternar entre diferentes modos de renderização e iluminação em tempo real.

### Características Principais

- **Renderização em tempo real** de múltiplos triângulos com animação de rotação
- **Benchmark automático** que incrementa progressivamente o número de triângulos
- **Três modos de iluminação**: Sem luz, Omnidirecional e Spot
- **Toggle entre textura e cor** para análise comparativa de performance
- **Exportação de dados** em formato CSV para análise posterior
- **Visualização gráfica** dos resultados usando Python/Matplotlib

## 🎮 Controles

### Teclado

| Tecla | Função |
|-------|--------|
| `W` | Aumenta 10 triângulos |
| `S` | Diminui 10 triângulos |
| `↑` | Aumenta 100 triângulos |
| `↓` | Diminui 100 triângulos |
| `Q` | Alterna entre modo Textura e Cor |
| `A/←` | Diminui modo de iluminação |
| `D/→` | Aumenta modo de iluminação |
| `B` | Inicia benchmark automático |
| `R` | Reseta para 100 triângulos |

### Modos de Iluminação

0. **SEM LUZ**: Renderização básica com cores dos vértices
1. **OMNIDIRECIONAL**: Luz direcional uniforme
2. **SPOT**: Luz posicional com cone direcionado

## 🛠️ Requisitos

### Dependências C++

- **g++** com suporte a C++11
- **OpenGL**
- **GLUT/FreeGLUT**
- **GLU**

### Dependências Python (para análise)

- pandas
- matplotlib
- numpy

## 📦 Instalação

### Linux (Ubuntu/Debian)

```bash
# Instalar dependências OpenGL/GLUT
sudo apt-get update
sudo apt-get install freeglut3-dev libglu1-mesa-dev mesa-common-dev build-essential

# Instalar dependências Python
pip install pandas matplotlib numpy
```

## 🚀 Compilação e Execução

### Usando o script de compilação

```bash
cd Traingulos
chmod +x compile.sh

# Compilar apenas
./compile.sh

# Compilar e executar
./compile.sh run
```

### Compilação manual

```bash
cd Traingulos
g++ -Wall -std=c++11 main.cpp -o bin/Debug/Traingulos -lglut -lGLU -lGL -lm
./bin/Debug/Traingulos
```

## 📊 Análise de Dados

### Executando o Benchmark

1. Execute o programa C++
2. Pressione `B` para iniciar o benchmark automático
3. O sistema incrementará automaticamente os triângulos em 10.000 unidades
4. O benchmark para quando o FPS cai abaixo de 10
5. Os dados são salvos automaticamente em `benchmark_data.csv`

### Gerando Gráficos

```bash
python triangulos-benchmark.py
```

O script Python irá:
- Ler os dados do arquivo CSV
- Calcular pontos de cruzamento com limiares de FPS (50, 30, 20, 15)
- Gerar um gráfico interativo mostrando a relação FPS vs. Triângulos
- Anotar os pontos críticos de performance

## 📈 Estrutura do Projeto

```
ProjTriangulos/
├── README.md                    # Este arquivo
├── triangulos-benchmark.py      # Script de análise e visualização
├── primeiro_teste.csv          # Dados de teste 1
├── segundo_teste.csv           # Dados de teste 2
├── terceiro_teste.csv          # Dados de teste 3
├── quarto_teste.csv            # Dados de teste 4
└── Traingulos/
    ├── main.cpp                # Código fonte principal
    ├── compile.sh              # Script de compilação
    └── bin/Debug/              # Executáveis compilados
```

## 🔬 Experimentos Realizados

O projeto inclui quatro conjuntos de testes (`primeiro_teste.csv` a `quarto_teste.csv`) que demonstram diferentes cenários de performance, permitindo análise comparativa entre:

- Renderização com textura vs. cor sólida
- Diferentes modos de iluminação
- Impacto do número de triângulos no FPS

## 📝 Formato dos Dados

O arquivo CSV gerado possui o seguinte formato:

```csv
Triangulos,FPS
100,59.98
10100,60.03
20100,59.99
...
```

## 🎯 Objetivos do Projeto

- Demonstrar conceitos de renderização OpenGL
- Medir impacto de diferentes técnicas de renderização na performance
- Fornecer ferramenta de benchmark para análise de capacidade gráfica
- Ensinar otimização de aplicações gráficas em tempo real

## 📄 Licença

Projeto desenvolvido para fins educacionais na UEA (Universidade do Estado do Amazonas).

## 👨‍💻 Autor

Ian Marcony

---

**Nota**: O limite de FPS para parada do benchmark é configurável através da constante `FPS_STOP_THRESHOLD` no código fonte (padrão: 10 FPS).
