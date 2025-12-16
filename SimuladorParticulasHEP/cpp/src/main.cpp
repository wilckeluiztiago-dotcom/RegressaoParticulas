/**
 * @file main.cpp
 * @brief Demonstração do Simulador de Física de Partículas
 * @author Luiz Tiago Wilcke
 * @version 1.0
 * 
 * Aplica Modelos Lineares à análise de dados de física de partículas.
 */

#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include "constantes.hpp"
#include "vetor4.hpp"
#include "modelos_lineares.hpp"

using namespace particulas;

void linhaHorizontal() {
    std::cout << std::string(70, '=') << std::endl;
}

int main() {
    std::cout << std::fixed << std::setprecision(PRECISAO_DIGITOS);
    
    linhaHorizontal();
    std::cout << "SIMULADOR DE FÍSICA DE PARTÍCULAS" << std::endl;
    std::cout << "Modelos Lineares Aplicados - Autor: Luiz Tiago Wilcke" << std::endl;
    linhaHorizontal();
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 1: Constantes Físicas
    // ========================================================================
    std::cout << ">>> CONSTANTES FÍSICAS" << std::endl;
    std::cout << "Velocidade da luz: " << VELOCIDADE_LUZ << " m/s" << std::endl;
    std::cout << "Massa do elétron:  " << MASSA_ELETRON << " MeV/c²" << std::endl;
    std::cout << "Massa do múon:     " << MASSA_MUON << " MeV/c²" << std::endl;
    std::cout << "Massa do próton:   " << MASSA_PROTON << " MeV/c²" << std::endl;
    std::cout << "Vida média múon:   " << VIDA_MEDIA_MUON * 1e6 << " μs" << std::endl;
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 2: 4-Vetores Relativísticos
    // ========================================================================
    linhaHorizontal();
    std::cout << ">>> 4-VETORES RELATIVÍSTICOS" << std::endl;
    std::cout << std::endl;
    
    // Próton em repouso
    Vetor4 protonRepouso = Vetor4::emRepouso(MASSA_PROTON);
    std::cout << "Próton em repouso:" << std::endl;
    std::cout << "  " << protonRepouso.paraTexto() << std::endl;
    std::cout << "  β = " << protonRepouso.beta() << std::endl;
    std::cout << "  γ = " << protonRepouso.gama() << std::endl;
    std::cout << std::endl;
    
    // Próton com momento
    Vetor4 protonMovendo(1000.0, 0, 0, 300.0);  // E=1000 MeV, pz=300 MeV/c
    std::cout << "Próton em movimento:" << std::endl;
    std::cout << "  " << protonMovendo.paraTexto() << std::endl;
    std::cout << "  β = " << protonMovendo.beta() << std::endl;
    std::cout << "  γ = " << protonMovendo.gama() << std::endl;
    std::cout << "  Rapidez y = " << protonMovendo.rapidez() << std::endl;
    std::cout << std::endl;
    
    // Invariante de massa de sistema de 2 partículas
    Vetor4 eletron(10.0, 5.0, 0, 8.0);
    Vetor4 positron(10.0, -5.0, 0, -8.0);
    Vetor4 sistema = eletron + positron;
    std::cout << "Colisão e⁺e⁻:" << std::endl;
    std::cout << "  Massa invariante do sistema: " << sistema.massaInvariante() << " MeV/c²" << std::endl;
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 3: Regressão Linear Simples
    // ========================================================================
    linhaHorizontal();
    std::cout << ">>> MODELO LINEAR: REGRESSÃO" << std::endl;
    std::cout << std::endl;
    
    // Dados: Energia vs Seção de Choque (simulados)
    std::vector<double> energia = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    std::vector<double> secao = {2.1, 4.3, 5.8, 8.2, 10.1, 11.9, 14.2, 16.0, 17.9, 20.1};
    
    ModeloLinear modelo(energia, secao);
    ResultadoRegressao resultado = modelo.ajustarRegressaoLinear();
    
    std::cout << resultado.paraTexto() << std::endl;
    
    std::cout << "Predição para E = 55 MeV: σ = " << modelo.predizer(55) << " mb" << std::endl;
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 4: Ajuste de Decaimento Exponencial
    // ========================================================================
    linhaHorizontal();
    std::cout << ">>> MODELO LINEAR: DECAIMENTO EXPONENCIAL" << std::endl;
    std::cout << "ln(N) = ln(N₀) - t/τ  → Regressão Linear!" << std::endl;
    std::cout << std::endl;
    
    // Dados de decaimento do múon (simulados)
    std::vector<double> tempo = {0, 0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 4.5}; // μs
    std::vector<double> contagem = {1000, 799, 638, 510, 407, 325, 260, 208, 166, 133};
    
    ResultadoRegressao decaimento = ajustarDecaimentoExponencial(tempo, contagem);
    
    std::cout << "Ajuste: ln(N) = a + b·t" << std::endl;
    std::cout << "  a (ln N₀) = " << decaimento.coeficienteLinear << std::endl;
    std::cout << "  b (-1/τ)  = " << decaimento.coeficienteAngular << std::endl;
    std::cout << "  R² = " << decaimento.coeficienteDeterminacao << std::endl;
    std::cout << std::endl;
    
    double vidaMedia = -1.0 / decaimento.coeficienteAngular;
    std::cout << "Vida média calculada: τ = " << vidaMedia << " μs" << std::endl;
    std::cout << "Vida média teórica:   τ = " << VIDA_MEDIA_MUON * 1e6 << " μs" << std::endl;
    std::cout << "Erro relativo: " << std::abs(vidaMedia - VIDA_MEDIA_MUON*1e6) / (VIDA_MEDIA_MUON*1e6) * 100 << "%" << std::endl;
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 5: Lei de Potência (Log-Log)
    // ========================================================================
    linhaHorizontal();
    std::cout << ">>> MODELO LINEAR: LEI DE POTÊNCIA" << std::endl;
    std::cout << "log(σ) = log(A) + n·log(E)  → Regressão Linear!" << std::endl;
    std::cout << std::endl;
    
    // Dados de seção de choque vs energia (σ ∝ E^(-2) para Rutherford)
    std::vector<double> E = {1, 2, 5, 10, 20, 50, 100};
    std::vector<double> sigma = {100, 25, 4, 1, 0.25, 0.04, 0.01};
    
    ResultadoRegressao leiPotencia = ajustarLeiPotencia(E, sigma);
    
    std::cout << "Ajuste: log(σ) = log(A) + n·log(E)" << std::endl;
    std::cout << "  log(A) = " << leiPotencia.coeficienteLinear << std::endl;
    std::cout << "  n = " << leiPotencia.coeficienteAngular << std::endl;
    std::cout << "  R² = " << leiPotencia.coeficienteDeterminacao << std::endl;
    std::cout << std::endl;
    std::cout << "Expoente encontrado: n = " << leiPotencia.coeficienteAngular << std::endl;
    std::cout << "Expoente teórico (Rutherford): n = -2" << std::endl;
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 6: Regressão com Incertezas (Ponderada)
    // ========================================================================
    linhaHorizontal();
    std::cout << ">>> MODELO LINEAR: REGRESSÃO PONDERADA" << std::endl;
    std::cout << std::endl;
    
    DadosExperimentais dados;
    dados.x = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    dados.y = {2.1, 4.0, 6.2, 7.9, 10.1, 12.0, 13.8, 16.1, 18.0, 20.2};
    dados.sigmaY = {0.5, 0.4, 0.5, 0.3, 0.4, 0.5, 0.4, 0.3, 0.5, 0.4};
    
    ModeloLinear modeloPond(dados);
    ResultadoRegressao resPond = modeloPond.ajustarRegressaoPonderada();
    
    std::cout << resPond.paraTexto() << std::endl;
    
    // ========================================================================
    // RESUMO
    // ========================================================================
    linhaHorizontal();
    std::cout << "RESUMO: MODELOS LINEARES EM FÍSICA DE PARTÍCULAS" << std::endl;
    linhaHorizontal();
    std::cout << std::endl;
    std::cout << "1. Regressão Linear Simples: σ(E) vs E" << std::endl;
    std::cout << "2. Decaimento Exponencial: ln(N) vs t → vida média τ" << std::endl;
    std::cout << "3. Lei de Potência: log(σ) vs log(E) → expoente n" << std::endl;
    std::cout << "4. Regressão Ponderada: considera incertezas experimentais" << std::endl;
    std::cout << std::endl;
    std::cout << "Todas as análises usam o modelo linear Y = a + b·X" << std::endl;
    std::cout << "com mínimos quadrados (ordinários ou ponderados)." << std::endl;
    std::cout << std::endl;
    
    linhaHorizontal();
    std::cout << "FIM DA DEMONSTRAÇÃO" << std::endl;
    linhaHorizontal();
    
    return 0;
}
