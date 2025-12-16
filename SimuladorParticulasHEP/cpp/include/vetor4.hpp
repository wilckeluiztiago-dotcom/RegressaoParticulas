/**
 * @file vetor4.hpp
 * @brief 4-vetores relativísticos para física de partículas
 * @author Luiz Tiago Wilcke
 * @version 1.0
 */

#ifndef VETOR4_HPP
#define VETOR4_HPP

#include <cmath>
#include <sstream>
#include <iomanip>
#include "constantes.hpp"

namespace particulas {

constexpr int PRECISAO_DIGITOS = 5;
constexpr double TOLERANCIA = 1e-10;

/**
 * @class Vetor4
 * @brief 4-vetor relativístico (E, px, py, pz)
 */
class Vetor4 {
private:
    double energia_;
    double px_, py_, pz_;

public:
    Vetor4() : energia_(0), px_(0), py_(0), pz_(0) {}
    
    Vetor4(double e, double px, double py, double pz)
        : energia_(e), px_(px), py_(py), pz_(pz) {}
    
    static Vetor4 emRepouso(double massa) {
        return Vetor4(massa, 0, 0, 0);
    }
    
    double getEnergia() const { return energia_; }
    double getPx() const { return px_; }
    double getPy() const { return py_; }
    double getPz() const { return pz_; }
    
    double momento() const {
        return std::sqrt(px_*px_ + py_*py_ + pz_*pz_);
    }
    
    double momentoTransverso() const {
        return std::sqrt(px_*px_ + py_*py_);
    }
    
    double massaInvariante() const {
        double m2 = energia_*energia_ - px_*px_ - py_*py_ - pz_*pz_;
        return m2 > 0 ? std::sqrt(m2) : 0;
    }
    
    double beta() const {
        return energia_ > TOLERANCIA ? momento() / energia_ : 0;
    }
    
    double gama() const {
        double m = massaInvariante();
        return m > TOLERANCIA ? energia_ / m : 0;
    }
    
    double rapidez() const {
        if (std::abs(energia_) <= std::abs(pz_)) return 0;
        return 0.5 * std::log((energia_ + pz_) / (energia_ - pz_));
    }
    
    Vetor4 operator+(const Vetor4& outro) const {
        return Vetor4(energia_ + outro.energia_, px_ + outro.px_,
                      py_ + outro.py_, pz_ + outro.pz_);
    }
    
    Vetor4 operator-(const Vetor4& outro) const {
        return Vetor4(energia_ - outro.energia_, px_ - outro.px_,
                      py_ - outro.py_, pz_ - outro.pz_);
    }
    
    Vetor4 operator*(double f) const {
        return Vetor4(energia_*f, px_*f, py_*f, pz_*f);
    }
    
    double produtoEscalar(const Vetor4& outro) const {
        return energia_*outro.energia_ - px_*outro.px_ - py_*outro.py_ - pz_*outro.pz_;
    }
    
    Vetor4 boostZ(double betaZ) const {
        double gamma = 1.0 / std::sqrt(1.0 - betaZ*betaZ);
        return Vetor4(gamma*(energia_ - betaZ*pz_), px_, py_, gamma*(pz_ - betaZ*energia_));
    }
    
    std::string paraTexto() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        oss << "(E=" << energia_ << ", p=" << momento() << ", m=" << massaInvariante() << ")";
        return oss.str();
    }
};

} // namespace particulas

#endif
