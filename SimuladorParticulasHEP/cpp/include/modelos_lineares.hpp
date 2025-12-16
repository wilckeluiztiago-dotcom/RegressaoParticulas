/**
 * @file modelos_lineares.hpp
 * @brief Modelos Lineares aplicados à Física de Partículas
 * @author Luiz Tiago Wilcke
 * @version 1.0
 * 
 * Implementa técnicas de Modelos Lineares para análise de dados
 * em física de partículas: regressão linear, mínimos quadrados,
 * ajuste de picos, análise de variância.
 */

#ifndef MODELOS_LINEARES_HPP
#define MODELOS_LINEARES_HPP

#include <vector>
#include <cmath>
#include <numeric>
#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include "vetor4.hpp"

namespace particulas {

// ============================================================================
// ESTRUTURAS DE DADOS
// ============================================================================

/**
 * @struct DadosExperimentais
 * @brief Armazena dados experimentais com incertezas
 */
struct DadosExperimentais {
    std::vector<double> x;          ///< Variável independente
    std::vector<double> y;          ///< Variável dependente
    std::vector<double> sigmaX;     ///< Incerteza em x
    std::vector<double> sigmaY;     ///< Incerteza em y
    std::string nomeX;              ///< Nome da variável x
    std::string nomeY;              ///< Nome da variável y
    std::string unidadeX;           ///< Unidade de x
    std::string unidadeY;           ///< Unidade de y
    
    DadosExperimentais() = default;
    
    size_t tamanho() const { return x.size(); }
    
    bool valido() const {
        return x.size() == y.size() && !x.empty();
    }
};

/**
 * @struct ResultadoRegressao
 * @brief Resultado de uma regressão linear
 */
struct ResultadoRegressao {
    // Parâmetros do ajuste: y = a + b*x
    double coeficienteAngular;      ///< b (slope)
    double coeficienteLinear;       ///< a (intercepto)
    
    // Incertezas
    double incertezaAngular;        ///< σ_b
    double incertezaLinear;         ///< σ_a
    
    // Qualidade do ajuste
    double coeficienteDeterminacao; ///< R² (0 a 1)
    double coeficienteCorrelacao;   ///< r (-1 a 1)
    double chiQuadrado;             ///< χ²
    double chiQuadradoReduzido;     ///< χ²/ndf
    int grausLiberdade;             ///< n - 2
    
    // Estatísticas
    double mediaX;
    double mediaY;
    double varianciaResidual;
    
    ResultadoRegressao() : coeficienteAngular(0), coeficienteLinear(0),
        incertezaAngular(0), incertezaLinear(0), coeficienteDeterminacao(0),
        coeficienteCorrelacao(0), chiQuadrado(0), chiQuadradoReduzido(0),
        grausLiberdade(0), mediaX(0), mediaY(0), varianciaResidual(0) {}
    
    std::string paraTexto() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        oss << "=== RESULTADO DA REGRESSÃO LINEAR ===" << std::endl;
        oss << "Modelo: y = a + b·x" << std::endl;
        oss << std::endl;
        oss << "PARÂMETROS:" << std::endl;
        oss << "  a (intercepto) = " << coeficienteLinear 
            << " ± " << incertezaLinear << std::endl;
        oss << "  b (inclinação) = " << coeficienteAngular 
            << " ± " << incertezaAngular << std::endl;
        oss << std::endl;
        oss << "QUALIDADE DO AJUSTE:" << std::endl;
        oss << "  R² = " << coeficienteDeterminacao << std::endl;
        oss << "  r  = " << coeficienteCorrelacao << std::endl;
        oss << "  χ² = " << chiQuadrado << std::endl;
        oss << "  χ²/ndf = " << chiQuadradoReduzido << std::endl;
        oss << "  ndf = " << grausLiberdade << std::endl;
        return oss.str();
    }
};

/**
 * @struct ResultadoAjustePico
 * @brief Resultado do ajuste de um pico (Gaussiana)
 */
struct ResultadoAjustePico {
    double amplitude;           ///< A (altura do pico)
    double media;               ///< μ (posição do pico)
    double desvio;              ///< σ (largura)
    double fundo;               ///< B (background constante)
    
    double incertezaAmplitude;
    double incertezaMedia;
    double incertezaDesvio;
    
    double chiQuadrado;
    int grausLiberdade;
    
    // Propriedades derivadas
    double larguraMeiaAltura() const { return 2.355 * desvio; } // FWHM
    double area() const { return amplitude * desvio * std::sqrt(2 * M_PI); }
};

// ============================================================================
// CLASSE MODELO LINEAR
// ============================================================================

/**
 * @class ModeloLinear
 * @brief Implementa regressão linear e análises estatísticas
 */
class ModeloLinear {
private:
    DadosExperimentais dados_;
    ResultadoRegressao resultado_;
    bool ajustado_;
    
public:
    // ========================================================================
    // CONSTRUTORES
    // ========================================================================
    
    ModeloLinear() : ajustado_(false) {}
    
    explicit ModeloLinear(const DadosExperimentais& dados) 
        : dados_(dados), ajustado_(false) {
        if (!dados_.valido()) {
            throw std::invalid_argument("Dados experimentais inválidos");
        }
    }
    
    ModeloLinear(const std::vector<double>& x, const std::vector<double>& y)
        : ajustado_(false) {
        dados_.x = x;
        dados_.y = y;
        if (!dados_.valido()) {
            throw std::invalid_argument("Vetores x e y devem ter mesmo tamanho");
        }
    }
    
    // ========================================================================
    // REGRESSÃO LINEAR SIMPLES (Mínimos Quadrados Ordinários)
    // ========================================================================
    
    /**
     * @brief Realiza regressão linear simples: y = a + b*x
     * @return Resultado da regressão
     */
    ResultadoRegressao ajustarRegressaoLinear() {
        size_t n = dados_.tamanho();
        if (n < 2) {
            throw std::runtime_error("Mínimo de 2 pontos necessários");
        }
        
        // Médias
        double somaX = std::accumulate(dados_.x.begin(), dados_.x.end(), 0.0);
        double somaY = std::accumulate(dados_.y.begin(), dados_.y.end(), 0.0);
        double mediaX = somaX / n;
        double mediaY = somaY / n;
        
        // Somatórios para mínimos quadrados
        double sxx = 0, syy = 0, sxy = 0;
        for (size_t i = 0; i < n; ++i) {
            double dx = dados_.x[i] - mediaX;
            double dy = dados_.y[i] - mediaY;
            sxx += dx * dx;
            syy += dy * dy;
            sxy += dx * dy;
        }
        
        // Coeficientes
        double b = sxy / sxx;  // Coeficiente angular
        double a = mediaY - b * mediaX;  // Coeficiente linear
        
        // Variância residual
        double ssr = 0;  // Soma dos quadrados dos resíduos
        for (size_t i = 0; i < n; ++i) {
            double residuo = dados_.y[i] - (a + b * dados_.x[i]);
            ssr += residuo * residuo;
        }
        double varianciaRes = ssr / (n - 2);
        
        // Incertezas dos parâmetros
        double sigmaB = std::sqrt(varianciaRes / sxx);
        double sigmaA = std::sqrt(varianciaRes * (1.0/n + mediaX*mediaX/sxx));
        
        // Coeficiente de determinação R²
        double rQuadrado = 1.0 - ssr / syy;
        
        // Coeficiente de correlação
        double r = sxy / std::sqrt(sxx * syy);
        
        // Preencher resultado
        resultado_.coeficienteAngular = b;
        resultado_.coeficienteLinear = a;
        resultado_.incertezaAngular = sigmaB;
        resultado_.incertezaLinear = sigmaA;
        resultado_.coeficienteDeterminacao = rQuadrado;
        resultado_.coeficienteCorrelacao = r;
        resultado_.chiQuadrado = ssr / varianciaRes;
        resultado_.grausLiberdade = n - 2;
        resultado_.chiQuadradoReduzido = resultado_.chiQuadrado / resultado_.grausLiberdade;
        resultado_.mediaX = mediaX;
        resultado_.mediaY = mediaY;
        resultado_.varianciaResidual = varianciaRes;
        
        ajustado_ = true;
        return resultado_;
    }
    
    // ========================================================================
    // REGRESSÃO LINEAR PONDERADA (com incertezas)
    // ========================================================================
    
    /**
     * @brief Regressão linear ponderada: considera incertezas em y
     * @return Resultado da regressão ponderada
     */
    ResultadoRegressao ajustarRegressaoPonderada() {
        size_t n = dados_.tamanho();
        if (n < 2) {
            throw std::runtime_error("Mínimo de 2 pontos necessários");
        }
        
        // Verificar se há incertezas
        if (dados_.sigmaY.empty()) {
            return ajustarRegressaoLinear();  // Fallback
        }
        
        // Pesos: w_i = 1/σ²_i
        std::vector<double> w(n);
        double somaW = 0;
        for (size_t i = 0; i < n; ++i) {
            if (dados_.sigmaY[i] <= 0) {
                throw std::runtime_error("Incerteza deve ser positiva");
            }
            w[i] = 1.0 / (dados_.sigmaY[i] * dados_.sigmaY[i]);
            somaW += w[i];
        }
        
        // Médias ponderadas
        double somaWX = 0, somaWY = 0;
        for (size_t i = 0; i < n; ++i) {
            somaWX += w[i] * dados_.x[i];
            somaWY += w[i] * dados_.y[i];
        }
        double mediaWX = somaWX / somaW;
        double mediaWY = somaWY / somaW;
        
        // Somatórios ponderados
        double sxx = 0, sxy = 0;
        for (size_t i = 0; i < n; ++i) {
            double dx = dados_.x[i] - mediaWX;
            sxx += w[i] * dx * dx;
            sxy += w[i] * dx * (dados_.y[i] - mediaWY);
        }
        
        // Coeficientes
        double b = sxy / sxx;
        double a = mediaWY - b * mediaWX;
        
        // Incertezas
        double sigmaB = std::sqrt(1.0 / sxx);
        double sigmaA = std::sqrt(1.0/somaW + mediaWX*mediaWX/sxx);
        
        // Chi-quadrado
        double chi2 = 0;
        for (size_t i = 0; i < n; ++i) {
            double residuo = dados_.y[i] - (a + b * dados_.x[i]);
            chi2 += (residuo * residuo) / (dados_.sigmaY[i] * dados_.sigmaY[i]);
        }
        
        // R² ponderado
        double ssyy = 0, ssr = 0;
        for (size_t i = 0; i < n; ++i) {
            ssyy += w[i] * std::pow(dados_.y[i] - mediaWY, 2);
            ssr += w[i] * std::pow(dados_.y[i] - (a + b * dados_.x[i]), 2);
        }
        double rQuadrado = 1.0 - ssr / ssyy;
        
        resultado_.coeficienteAngular = b;
        resultado_.coeficienteLinear = a;
        resultado_.incertezaAngular = sigmaB;
        resultado_.incertezaLinear = sigmaA;
        resultado_.coeficienteDeterminacao = rQuadrado;
        resultado_.coeficienteCorrelacao = std::sqrt(rQuadrado) * (b > 0 ? 1 : -1);
        resultado_.chiQuadrado = chi2;
        resultado_.grausLiberdade = n - 2;
        resultado_.chiQuadradoReduzido = chi2 / (n - 2);
        resultado_.mediaX = mediaWX;
        resultado_.mediaY = mediaWY;
        
        ajustado_ = true;
        return resultado_;
    }
    
    // ========================================================================
    // PREDIÇÃO E INTERVALOS
    // ========================================================================
    
    /**
     * @brief Prediz y para um dado x usando o modelo ajustado
     */
    double predizer(double x) const {
        if (!ajustado_) {
            throw std::runtime_error("Modelo não ajustado");
        }
        return resultado_.coeficienteLinear + resultado_.coeficienteAngular * x;
    }
    
    /**
     * @brief Calcula intervalo de confiança para a predição
     * @param x Valor de x
     * @param nivelConfianca Nível de confiança (ex: 0.95)
     * @return Par (limite inferior, limite superior)
     */
    std::pair<double, double> intervaloConfianca(double x, double nivelConfianca = 0.95) const {
        if (!ajustado_) {
            throw std::runtime_error("Modelo não ajustado");
        }
        
        // Aproximação usando distribuição normal (para n grande)
        double z = 1.96;  // Para 95%
        if (nivelConfianca == 0.99) z = 2.576;
        if (nivelConfianca == 0.90) z = 1.645;
        
        double yPred = predizer(x);
        size_t n = dados_.tamanho();
        
        double dx = x - resultado_.mediaX;
        double sxx = 0;
        for (size_t i = 0; i < n; ++i) {
            sxx += std::pow(dados_.x[i] - resultado_.mediaX, 2);
        }
        
        double se = std::sqrt(resultado_.varianciaResidual * (1.0/n + dx*dx/sxx));
        
        return {yPred - z * se, yPred + z * se};
    }
    
    /**
     * @brief Gera pontos da reta ajustada para plotagem
     */
    std::vector<std::pair<double, double>> gerarRetaAjustada(int numPontos = 100) const {
        if (!ajustado_ || dados_.x.empty()) {
            return {};
        }
        
        double xMin = *std::min_element(dados_.x.begin(), dados_.x.end());
        double xMax = *std::max_element(dados_.x.begin(), dados_.x.end());
        double passo = (xMax - xMin) / (numPontos - 1);
        
        std::vector<std::pair<double, double>> pontos;
        for (int i = 0; i < numPontos; ++i) {
            double xi = xMin + i * passo;
            pontos.push_back({xi, predizer(xi)});
        }
        
        return pontos;
    }
    
    // ========================================================================
    // ANÁLISE DE RESÍDUOS
    // ========================================================================
    
    /**
     * @brief Calcula os resíduos do ajuste
     */
    std::vector<double> calcularResiduos() const {
        if (!ajustado_) {
            throw std::runtime_error("Modelo não ajustado");
        }
        
        std::vector<double> residuos;
        for (size_t i = 0; i < dados_.tamanho(); ++i) {
            double yPred = predizer(dados_.x[i]);
            residuos.push_back(dados_.y[i] - yPred);
        }
        
        return residuos;
    }
    
    /**
     * @brief Calcula resíduos padronizados
     */
    std::vector<double> calcularResiduosPadronizados() const {
        auto residuos = calcularResiduos();
        double sigma = std::sqrt(resultado_.varianciaResidual);
        
        for (auto& r : residuos) {
            r /= sigma;
        }
        
        return residuos;
    }
    
    // ========================================================================
    // TESTES ESTATÍSTICOS
    // ========================================================================
    
    /**
     * @brief Teste t para significância do coeficiente angular
     * @return Estatística t
     */
    double testeT_CoeficienteAngular() const {
        if (!ajustado_ || resultado_.incertezaAngular < TOLERANCIA) {
            return 0;
        }
        return resultado_.coeficienteAngular / resultado_.incertezaAngular;
    }
    
    /**
     * @brief Teste F para significância da regressão
     * @return Estatística F
     */
    double testeF() const {
        if (!ajustado_) return 0;
        
        size_t n = dados_.tamanho();
        double ssreg = 0, ssr = 0;
        
        for (size_t i = 0; i < n; ++i) {
            double yPred = predizer(dados_.x[i]);
            ssreg += std::pow(yPred - resultado_.mediaY, 2);
            ssr += std::pow(dados_.y[i] - yPred, 2);
        }
        
        // F = (SSreg/1) / (SSres/(n-2))
        return (ssreg / 1.0) / (ssr / (n - 2));
    }
    
    // ========================================================================
    // GETTERS
    // ========================================================================
    
    const DadosExperimentais& getDados() const { return dados_; }
    const ResultadoRegressao& getResultado() const { return resultado_; }
    bool estaAjustado() const { return ajustado_; }
};

// ============================================================================
// APLICAÇÕES EM FÍSICA DE PARTÍCULAS
// ============================================================================

/**
 * @class AjustadorEspectro
 * @brief Ajusta espectros de massa/energia com modelos lineares
 */
class AjustadorEspectro {
private:
    std::vector<double> energia_;
    std::vector<double> contagem_;
    std::vector<double> incerteza_;
    
public:
    AjustadorEspectro() = default;
    
    void adicionarDados(const std::vector<double>& energia,
                        const std::vector<double>& contagem) {
        energia_ = energia;
        contagem_ = contagem;
        // Incerteza Poissoniana: σ = √N
        incerteza_.resize(contagem.size());
        for (size_t i = 0; i < contagem.size(); ++i) {
            incerteza_[i] = std::sqrt(std::max(1.0, contagem[i]));
        }
    }
    
    /**
     * @brief Ajusta fundo linear em uma região do espectro
     * @param eMin Energia mínima
     * @param eMax Energia máxima
     * @return Resultado da regressão do fundo
     */
    ResultadoRegressao ajustarFundo(double eMin, double eMax) {
        DadosExperimentais dados;
        
        for (size_t i = 0; i < energia_.size(); ++i) {
            if (energia_[i] >= eMin && energia_[i] <= eMax) {
                dados.x.push_back(energia_[i]);
                dados.y.push_back(contagem_[i]);
                dados.sigmaY.push_back(incerteza_[i]);
            }
        }
        
        ModeloLinear modelo(dados);
        return modelo.ajustarRegressaoPonderada();
    }
    
    /**
     * @brief Estima número de eventos de sinal (pico - fundo)
     * @param resultado Resultado do ajuste de fundo
     * @param posicaoPico Posição do pico
     * @param largura Largura da região do pico
     * @return Número estimado de eventos de sinal
     */
    double estimarSinal(const ResultadoRegressao& resultado,
                        double posicaoPico, double largura) {
        double somaTotal = 0;
        double somaFundo = 0;
        
        for (size_t i = 0; i < energia_.size(); ++i) {
            if (std::abs(energia_[i] - posicaoPico) <= largura/2) {
                somaTotal += contagem_[i];
                somaFundo += resultado.coeficienteLinear + 
                             resultado.coeficienteAngular * energia_[i];
            }
        }
        
        return somaTotal - somaFundo;
    }
};

/**
 * @brief Converte logaritmo para análise de decaimento exponencial
 * 
 * Para N(t) = N₀ e^(-λt), usamos ln(N) = ln(N₀) - λt
 * Que é linear em t com inclinação -λ
 */
inline ResultadoRegressao ajustarDecaimentoExponencial(
        const std::vector<double>& tempo,
        const std::vector<double>& contagem) {
    
    DadosExperimentais dados;
    dados.x = tempo;
    
    for (double n : contagem) {
        if (n > 0) {
            dados.y.push_back(std::log(n));
            // Propagação de erro: σ(ln N) ≈ 1/√N
            dados.sigmaY.push_back(1.0 / std::sqrt(n));
        }
    }
    
    ModeloLinear modelo(dados);
    ResultadoRegressao resultado = modelo.ajustarRegressaoPonderada();
    
    // Interpretar: ln(N₀) = a, λ = -b
    // Então: τ (vida média) = 1/λ = -1/b
    
    return resultado;
}

/**
 * @brief Analisa espalhamento usando modelo linear em log-log
 * 
 * Para σ ∝ E^n, usamos log(σ) = log(A) + n·log(E)
 */
inline ResultadoRegressao ajustarLeiPotencia(
        const std::vector<double>& x,
        const std::vector<double>& y) {
    
    DadosExperimentais dados;
    
    for (size_t i = 0; i < x.size(); ++i) {
        if (x[i] > 0 && y[i] > 0) {
            dados.x.push_back(std::log10(x[i]));
            dados.y.push_back(std::log10(y[i]));
        }
    }
    
    ModeloLinear modelo(dados);
    return modelo.ajustarRegressaoLinear();
}

} // namespace particulas

#endif // MODELOS_LINEARES_HPP
