# Simulador de Física de Partículas

> Aplicação de Modelos Lineares à Física de Partículas com núcleo matemático em C++ e interface gráfica em Python.

Autor: Luiz Tiago Wilcke  
Versão: 1.0

---

## Descrição

Este projeto aplica conceitos de Modelos Lineares (regressão linear, mínimos quadrados, análise de variância) à análise de dados em Física de Partículas de Alta Energia (HEP).

O sistema implementa:
- Cinemática relativística (4-vetores)
- Ajuste de curvas de decaimento
- Análise de seções de choque
- Propagação de incertezas

---

## Aplicações de Modelos Lineares

### 1. Decaimento Exponencial → Regressão Linear

O decaimento de partículas segue:
```
N(t) = N₀ · e^(-t/τ)
```

Aplicando logaritmo:
```
ln(N) = ln(N₀) - t/τ
```

Que é um modelo linear Y = a + bX onde:
- Y = ln(N)
- X = t
- a = ln(N₀)
- b = -1/τ

### 2. Lei de Potência → Regressão Log-Log

Seções de choque frequentemente seguem leis de potência:
```
σ(E) = A · E^n
```

Aplicando logaritmo:
```
log(σ) = log(A) + n · log(E)
```

Novamente, modelo linear!

### 3. Regressão Ponderada

Dados experimentais têm incertezas (σᵢ). Usamos mínimos quadrados ponderados:
```
χ² = Σ [(yᵢ - a - b·xᵢ)² / σᵢ²]
```

---

## Estrutura do Projeto

```
SimuladorParticulasHEP/
├── README.md
├── Makefile
├── cpp/
│   ├── include/
│   │   ├── constantes.hpp       # Constantes físicas
│   │   ├── vetor4.hpp           # 4-vetores relativísticos
│   │   └── modelos_lineares.hpp # Regressão e ajustes
│   └── src/
│       └── main.cpp             # Demonstração
└── python/
    ├── interface_principal.py   # GUI
    └── visualizador.py          # Gráficos
```

---

## Constantes Físicas Implementadas

| Constante | Valor | Unidade |
|-----------|-------|---------|
| Velocidade da luz | 299792458 | m/s |
| Massa do elétron | 0.511 | MeV/c² |
| Massa do múon | 105.66 | MeV/c² |
| Massa do próton | 938.27 | MeV/c² |
| Vida média do múon | 2.20 | μs |

---

## Módulos C++

### constantes.hpp
- Constantes físicas (c, ℏ, e, etc.)
- Massas de partículas (e, μ, π, K, p, n)
- Vidas médias
- Conversões de unidades

### vetor4.hpp
- Classe Vetor4 para 4-momento (E, px, py, pz)
- Massa invariante: m² = E² - p²
- Fator de Lorentz γ
- Boost de Lorentz

### modelos_lineares.hpp
- Regressão Linear Simples (y = a + bx)
- Regressão Ponderada (com incertezas)
- Coeficiente de determinação R²
- Teste χ²
- Análise de resíduos
- Intervalos de confiança

---

## Como Usar

### Compilar e Executar (C++)

```bash
cd SimuladorParticulasHEP
make build
./build/bin/simulador
```

### Ou manualmente:

```bash
g++ -std=c++17 -O2 -I./cpp/include -o simulador cpp/src/main.cpp
./simulador
```

---

## Exemplo de Saída

```
=== MODELO LINEAR: DECAIMENTO EXPONENCIAL ===
ln(N) = ln(N₀) - t/τ  → Regressão Linear!

Ajuste: ln(N) = a + b·t
  a (ln N₀) = 6.90776
  b (-1/τ)  = -0.45455
  R² = 0.99998

Vida média calculada: τ = 2.20001 μs
Vida média teórica:   τ = 2.19698 μs
Erro relativo: 0.14%
```

---

## Teoria: Por que Modelos Lineares?

Muitos fenômenos físicos podem ser linearizados:

| Fenômeno | Equação Original | Transformação | Modelo Linear |
|----------|------------------|---------------|---------------|
| Decaimento | N = N₀e^(-λt) | ln(N) | Y = a - λt |
| Lei de potência | σ = AE^n | log(σ), log(E) | Y = a + nX |
| Arrhenius | k = Ae^(-Ea/RT) | ln(k) | Y = a - Ea/R·(1/T) |

---

## Requisitos

### C++
- Compilador C++17 (g++ 9+)
- Sem dependências externas

### Python
- Python 3.8+
- matplotlib
- numpy
- tkinter

---

## Licença

MIT License - Luiz Tiago Wilcke
