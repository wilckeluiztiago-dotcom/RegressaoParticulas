/**
 * @file constantes.hpp
 * @brief Constantes físicas fundamentais para física de partículas
 * @author Luiz Tiago Wilcke
 * @version 1.0
 * 
 * Constantes em unidades naturais e SI para cálculos de física de partículas.
 * Variáveis em português.
 */

#ifndef CONSTANTES_HPP
#define CONSTANTES_HPP

#include <cmath>
#include <string>
#include <map>

namespace particulas {

// ============================================================================
// CONSTANTES FUNDAMENTAIS (Unidades SI)
// ============================================================================

/// Velocidade da luz no vácuo [m/s]
constexpr double VELOCIDADE_LUZ = 299792458.0;

/// Velocidade da luz ao quadrado [m²/s²]
constexpr double C_QUADRADO = VELOCIDADE_LUZ * VELOCIDADE_LUZ;

/// Constante de Planck [J·s]
constexpr double CONSTANTE_PLANCK = 6.62607015e-34;

/// Constante de Planck reduzida (ħ = h/2π) [J·s]
constexpr double H_BARRA = CONSTANTE_PLANCK / (2.0 * M_PI);

/// Carga elementar [C]
constexpr double CARGA_ELEMENTAR = 1.602176634e-19;

/// Massa do elétron [kg]
constexpr double MASSA_ELETRON_KG = 9.1093837015e-31;

/// Massa do próton [kg]
constexpr double MASSA_PROTON_KG = 1.67262192369e-27;

/// Massa do nêutron [kg]
constexpr double MASSA_NEUTRON_KG = 1.67492749804e-27;

/// Constante de estrutura fina (α ≈ 1/137)
constexpr double CONSTANTE_ESTRUTURA_FINA = 7.2973525693e-3;

/// Permissividade do vácuo [F/m]
constexpr double PERMISSIVIDADE_VACUO = 8.8541878128e-12;

/// Raio clássico do elétron [m]
constexpr double RAIO_CLASSICO_ELETRON = 2.8179403262e-15;

// ============================================================================
// MASSAS DE PARTÍCULAS [MeV/c²]
// ============================================================================

/// Massa do elétron [MeV/c²]
constexpr double MASSA_ELETRON = 0.51099895;

/// Massa do múon [MeV/c²]
constexpr double MASSA_MUON = 105.6583755;

/// Massa do tau [MeV/c²]
constexpr double MASSA_TAU = 1776.86;

/// Massa do píon carregado [MeV/c²]
constexpr double MASSA_PION_CARREGADO = 139.57039;

/// Massa do píon neutro [MeV/c²]
constexpr double MASSA_PION_NEUTRO = 134.9768;

/// Massa do káon carregado [MeV/c²]
constexpr double MASSA_KAON_CARREGADO = 493.677;

/// Massa do káon neutro [MeV/c²]
constexpr double MASSA_KAON_NEUTRO = 497.611;

/// Massa do próton [MeV/c²]
constexpr double MASSA_PROTON = 938.27208816;

/// Massa do nêutron [MeV/c²]
constexpr double MASSA_NEUTRON = 939.56542052;

/// Massa do bóson W [GeV/c²]
constexpr double MASSA_BOSON_W = 80.379;

/// Massa do bóson Z [GeV/c²]
constexpr double MASSA_BOSON_Z = 91.1876;

/// Massa do bóson de Higgs [GeV/c²]
constexpr double MASSA_HIGGS = 125.10;

// ============================================================================
// VIDAS MÉDIAS [segundos]
// ============================================================================

/// Vida média do múon [s]
constexpr double VIDA_MEDIA_MUON = 2.1969811e-6;

/// Vida média do píon carregado [s]
constexpr double VIDA_MEDIA_PION_CARREGADO = 2.6033e-8;

/// Vida média do píon neutro [s]
constexpr double VIDA_MEDIA_PION_NEUTRO = 8.52e-17;

/// Vida média do nêutron [s]
constexpr double VIDA_MEDIA_NEUTRON = 879.4;

/// Vida média do káon carregado [s]
constexpr double VIDA_MEDIA_KAON_CARREGADO = 1.2380e-8;

// ============================================================================
// CONVERSÕES DE UNIDADES
// ============================================================================

/// Conversão MeV para Joules
constexpr double MEV_PARA_JOULES = 1.602176634e-13;

/// Conversão GeV para MeV
constexpr double GEV_PARA_MEV = 1000.0;

/// Conversão fm (femtômetro) para metros
constexpr double FM_PARA_METROS = 1.0e-15;

/// Conversão barn para m²
constexpr double BARN_PARA_M2 = 1.0e-28;

/// Conversão millibarn para barn
constexpr double MBARN_PARA_BARN = 1.0e-3;

// ============================================================================
// ENUMERAÇÕES
// ============================================================================

/**
 * @enum TipoParticula
 * @brief Tipos de partículas fundamentais
 */
enum class TipoParticula {
    ELETRON,
    POSITRON,
    MUON_MENOS,
    MUON_MAIS,
    TAU_MENOS,
    TAU_MAIS,
    NEUTRINO_E,
    ANTINEUTRINO_E,
    NEUTRINO_MU,
    ANTINEUTRINO_MU,
    FOTON,
    PION_MAIS,
    PION_MENOS,
    PION_ZERO,
    KAON_MAIS,
    KAON_MENOS,
    KAON_ZERO,
    PROTON,
    ANTIPROTON,
    NEUTRON,
    ANTINEUTRON
};

/**
 * @enum TipoInteracao
 * @brief Tipos de interações fundamentais
 */
enum class TipoInteracao {
    ELETROMAGNETICA,
    FRACA,
    FORTE,
    GRAVITACIONAL
};

// ============================================================================
// FUNÇÕES UTILITÁRIAS
// ============================================================================

/**
 * @brief Retorna a massa da partícula em MeV/c²
 */
inline double obterMassa(TipoParticula tipo) {
    switch (tipo) {
        case TipoParticula::ELETRON:
        case TipoParticula::POSITRON:
            return MASSA_ELETRON;
        case TipoParticula::MUON_MENOS:
        case TipoParticula::MUON_MAIS:
            return MASSA_MUON;
        case TipoParticula::TAU_MENOS:
        case TipoParticula::TAU_MAIS:
            return MASSA_TAU;
        case TipoParticula::PION_MAIS:
        case TipoParticula::PION_MENOS:
            return MASSA_PION_CARREGADO;
        case TipoParticula::PION_ZERO:
            return MASSA_PION_NEUTRO;
        case TipoParticula::KAON_MAIS:
        case TipoParticula::KAON_MENOS:
            return MASSA_KAON_CARREGADO;
        case TipoParticula::PROTON:
        case TipoParticula::ANTIPROTON:
            return MASSA_PROTON;
        case TipoParticula::NEUTRON:
        case TipoParticula::ANTINEUTRON:
            return MASSA_NEUTRON;
        case TipoParticula::FOTON:
        case TipoParticula::NEUTRINO_E:
        case TipoParticula::ANTINEUTRINO_E:
        case TipoParticula::NEUTRINO_MU:
        case TipoParticula::ANTINEUTRINO_MU:
            return 0.0;
        default:
            return 0.0;
    }
}

/**
 * @brief Retorna a carga da partícula em unidades de e
 */
inline double obterCarga(TipoParticula tipo) {
    switch (tipo) {
        case TipoParticula::ELETRON:
        case TipoParticula::MUON_MENOS:
        case TipoParticula::TAU_MENOS:
        case TipoParticula::PION_MENOS:
        case TipoParticula::KAON_MENOS:
        case TipoParticula::ANTIPROTON:
            return -1.0;
        case TipoParticula::POSITRON:
        case TipoParticula::MUON_MAIS:
        case TipoParticula::TAU_MAIS:
        case TipoParticula::PION_MAIS:
        case TipoParticula::KAON_MAIS:
        case TipoParticula::PROTON:
            return +1.0;
        default:
            return 0.0;
    }
}

/**
 * @brief Retorna o nome da partícula em português
 */
inline std::string obterNome(TipoParticula tipo) {
    switch (tipo) {
        case TipoParticula::ELETRON: return "Elétron";
        case TipoParticula::POSITRON: return "Pósitron";
        case TipoParticula::MUON_MENOS: return "Múon⁻";
        case TipoParticula::MUON_MAIS: return "Múon⁺";
        case TipoParticula::TAU_MENOS: return "Tau⁻";
        case TipoParticula::TAU_MAIS: return "Tau⁺";
        case TipoParticula::NEUTRINO_E: return "Neutrino eletrônico";
        case TipoParticula::ANTINEUTRINO_E: return "Antineutrino eletrônico";
        case TipoParticula::FOTON: return "Fóton";
        case TipoParticula::PION_MAIS: return "Píon⁺";
        case TipoParticula::PION_MENOS: return "Píon⁻";
        case TipoParticula::PION_ZERO: return "Píon⁰";
        case TipoParticula::KAON_MAIS: return "Káon⁺";
        case TipoParticula::KAON_MENOS: return "Káon⁻";
        case TipoParticula::PROTON: return "Próton";
        case TipoParticula::ANTIPROTON: return "Antipróton";
        case TipoParticula::NEUTRON: return "Nêutron";
        case TipoParticula::ANTINEUTRON: return "Antinêutron";
        default: return "Desconhecida";
    }
}

} // namespace particulas

#endif // CONSTANTES_HPP
