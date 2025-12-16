#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Simulador de Física de Partículas - Interface Gráfica
Aplicação de Modelos Lineares à Física de Partículas

Autor: Luiz Tiago Wilcke
Versão: 1.0
"""

import tkinter as tk
from tkinter import ttk, messagebox
import numpy as np

try:
    import matplotlib
    matplotlib.use('TkAgg')
    from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
    from matplotlib.figure import Figure
    MATPLOTLIB_OK = True
except ImportError:
    MATPLOTLIB_OK = False


class InterfacePrincipal(tk.Tk):
    """
    Interface gráfica para análise de física de partículas
    com modelos lineares.
    """
    
    TITULO = "Simulador de Física de Partículas"
    AUTOR = "Luiz Tiago Wilcke"
    
    def __init__(self):
        super().__init__()
        
        self.title(f"{self.TITULO} - {self.AUTOR}")
        self.geometry("1200x800")
        
        # Cores
        self.cores = {
            'bg': '#0d1117',
            'bg2': '#161b22',
            'texto': '#c9d1d9',
            'acento': '#58a6ff',
            'sucesso': '#3fb950',
            'destaque': '#f78166'
        }
        
        self.configure(bg=self.cores['bg'])
        self._configurar_estilo()
        self._criar_layout()
        
    def _configurar_estilo(self):
        estilo = ttk.Style()
        estilo.theme_use('clam')
        estilo.configure('TFrame', background=self.cores['bg'])
        estilo.configure('TLabel', background=self.cores['bg'], 
                        foreground=self.cores['texto'])
        estilo.configure('Titulo.TLabel', font=('Arial', 14, 'bold'),
                        foreground=self.cores['acento'])
        estilo.configure('TButton', font=('Arial', 10))
        
    def _criar_layout(self):
        # Frame principal
        main = ttk.Frame(self)
        main.pack(fill=tk.BOTH, expand=True, padx=10, pady=10)
        
        # Título
        titulo = ttk.Label(main, text="⚛ FÍSICA DE PARTÍCULAS - MODELOS LINEARES",
                          style='Titulo.TLabel')
        titulo.pack(pady=10)
        
        # Notebook com abas
        notebook = ttk.Notebook(main)
        notebook.pack(fill=tk.BOTH, expand=True)
        
        # Aba 1: Regressão Linear
        self._criar_aba_regressao(notebook)
        
        # Aba 2: Decaimento
        self._criar_aba_decaimento(notebook)
        
        # Aba 3: 4-Vetores
        self._criar_aba_vetores(notebook)
        
    def _criar_aba_regressao(self, notebook):
        frame = ttk.Frame(notebook)
        notebook.add(frame, text="📈 Regressão Linear")
        
        # Painel esquerdo - parâmetros
        painel_esq = ttk.Frame(frame)
        painel_esq.pack(side=tk.LEFT, fill=tk.Y, padx=10, pady=10)
        
        ttk.Label(painel_esq, text="DADOS EXPERIMENTAIS", 
                 style='Titulo.TLabel').pack(pady=10)
        
        ttk.Label(painel_esq, text="Valores X (separados por vírgula):").pack()
        self.entrada_x = ttk.Entry(painel_esq, width=40)
        self.entrada_x.insert(0, "1, 2, 3, 4, 5, 6, 7, 8, 9, 10")
        self.entrada_x.pack(pady=5)
        
        ttk.Label(painel_esq, text="Valores Y (separados por vírgula):").pack()
        self.entrada_y = ttk.Entry(painel_esq, width=40)
        self.entrada_y.insert(0, "2.1, 4.0, 6.2, 7.9, 10.1, 12.0, 13.8, 16.1, 18.0, 20.2")
        self.entrada_y.pack(pady=5)
        
        ttk.Button(painel_esq, text="Ajustar Regressão",
                  command=self._ajustar_regressao).pack(pady=20)
        
        # Resultado
        self.resultado_reg = tk.Text(painel_esq, height=15, width=45,
                                     bg=self.cores['bg2'], fg=self.cores['texto'])
        self.resultado_reg.pack(pady=10)
        
        # Painel direito - gráfico
        if MATPLOTLIB_OK:
            self.fig_reg = Figure(figsize=(6, 5), facecolor=self.cores['bg'])
            self.ax_reg = self.fig_reg.add_subplot(111)
            self._config_eixo(self.ax_reg)
            
            canvas = FigureCanvasTkAgg(self.fig_reg, frame)
            canvas.get_tk_widget().pack(side=tk.RIGHT, fill=tk.BOTH, expand=True)
            self.canvas_reg = canvas
            
    def _criar_aba_decaimento(self, notebook):
        frame = ttk.Frame(notebook)
        notebook.add(frame, text="☢ Decaimento")
        
        painel = ttk.Frame(frame)
        painel.pack(fill=tk.BOTH, expand=True, padx=20, pady=20)
        
        ttk.Label(painel, text="ANÁLISE DE DECAIMENTO EXPONENCIAL",
                 style='Titulo.TLabel').pack(pady=10)
        
        ttk.Label(painel, text="N(t) = N₀ · exp(-t/τ)  →  ln(N) = ln(N₀) - t/τ").pack()
        
        frame_params = ttk.Frame(painel)
        frame_params.pack(pady=20)
        
        ttk.Label(frame_params, text="N₀ (contagem inicial):").grid(row=0, column=0)
        self.entrada_n0 = ttk.Entry(frame_params, width=15)
        self.entrada_n0.insert(0, "1000")
        self.entrada_n0.grid(row=0, column=1, padx=10)
        
        ttk.Label(frame_params, text="τ (vida média em μs):").grid(row=1, column=0)
        self.entrada_tau = ttk.Entry(frame_params, width=15)
        self.entrada_tau.insert(0, "2.2")
        self.entrada_tau.grid(row=1, column=1, padx=10)
        
        ttk.Label(frame_params, text="Tempo máximo (μs):").grid(row=2, column=0)
        self.entrada_tmax = ttk.Entry(frame_params, width=15)
        self.entrada_tmax.insert(0, "10")
        self.entrada_tmax.grid(row=2, column=1, padx=10)
        
        ttk.Button(painel, text="Simular e Ajustar",
                  command=self._simular_decaimento).pack(pady=10)
        
        self.resultado_dec = tk.Text(painel, height=10, width=60,
                                     bg=self.cores['bg2'], fg=self.cores['texto'])
        self.resultado_dec.pack(pady=10)
        
        if MATPLOTLIB_OK:
            self.fig_dec = Figure(figsize=(8, 4), facecolor=self.cores['bg'])
            self.ax_dec1 = self.fig_dec.add_subplot(121)
            self.ax_dec2 = self.fig_dec.add_subplot(122)
            self._config_eixo(self.ax_dec1)
            self._config_eixo(self.ax_dec2)
            
            canvas = FigureCanvasTkAgg(self.fig_dec, painel)
            canvas.get_tk_widget().pack(fill=tk.BOTH, expand=True)
            self.canvas_dec = canvas
            
    def _criar_aba_vetores(self, notebook):
        frame = ttk.Frame(notebook)
        notebook.add(frame, text="🚀 4-Vetores")
        
        painel = ttk.Frame(frame)
        painel.pack(fill=tk.BOTH, expand=True, padx=20, pady=20)
        
        ttk.Label(painel, text="4-VETORES RELATIVÍSTICOS",
                 style='Titulo.TLabel').pack(pady=10)
        
        ttk.Label(painel, text="p = (E, px, py, pz)    m² = E² - p²").pack()
        
        frame_entrada = ttk.Frame(painel)
        frame_entrada.pack(pady=20)
        
        labels = ["E (MeV)", "px (MeV/c)", "py (MeV/c)", "pz (MeV/c)"]
        self.entradas_p4 = []
        defaults = ["1000", "0", "0", "300"]
        
        for i, (lbl, val) in enumerate(zip(labels, defaults)):
            ttk.Label(frame_entrada, text=lbl).grid(row=0, column=i, padx=5)
            e = ttk.Entry(frame_entrada, width=12)
            e.insert(0, val)
            e.grid(row=1, column=i, padx=5)
            self.entradas_p4.append(e)
        
        ttk.Button(painel, text="Calcular Propriedades",
                  command=self._calcular_4vetor).pack(pady=10)
        
        self.resultado_p4 = tk.Text(painel, height=15, width=50,
                                    bg=self.cores['bg2'], fg=self.cores['texto'],
                                    font=('Consolas', 11))
        self.resultado_p4.pack(pady=10)
        
    def _config_eixo(self, ax):
        ax.set_facecolor(self.cores['bg2'])
        ax.tick_params(colors=self.cores['texto'])
        for spine in ax.spines.values():
            spine.set_color(self.cores['texto'])
            
    def _ajustar_regressao(self):
        try:
            x = np.array([float(v.strip()) for v in self.entrada_x.get().split(',')])
            y = np.array([float(v.strip()) for v in self.entrada_y.get().split(',')])
            
            n = len(x)
            mx, my = np.mean(x), np.mean(y)
            
            sxx = np.sum((x - mx)**2)
            sxy = np.sum((x - mx) * (y - my))
            syy = np.sum((y - my)**2)
            
            b = sxy / sxx
            a = my - b * mx
            
            y_pred = a + b * x
            ssr = np.sum((y - y_pred)**2)
            r2 = 1 - ssr / syy
            r = np.sign(b) * np.sqrt(r2)
            
            var_res = ssr / (n - 2)
            sigma_b = np.sqrt(var_res / sxx)
            sigma_a = np.sqrt(var_res * (1/n + mx**2/sxx))
            
            texto = f"""
RESULTADO DA REGRESSÃO LINEAR
==============================
Modelo: y = a + b·x

PARÂMETROS:
  a (intercepto) = {a:.5f} ± {sigma_a:.5f}
  b (inclinação) = {b:.5f} ± {sigma_b:.5f}

QUALIDADE DO AJUSTE:
  R² = {r2:.5f}
  r  = {r:.5f}
  
EQUAÇÃO: y = {a:.4f} + {b:.4f}·x
"""
            self.resultado_reg.delete(1.0, tk.END)
            self.resultado_reg.insert(tk.END, texto)
            
            # Plotar
            if MATPLOTLIB_OK:
                self.ax_reg.clear()
                self._config_eixo(self.ax_reg)
                
                self.ax_reg.scatter(x, y, color=self.cores['destaque'], s=50, label='Dados')
                
                x_line = np.linspace(min(x), max(x), 100)
                y_line = a + b * x_line
                self.ax_reg.plot(x_line, y_line, color=self.cores['sucesso'], 
                                linewidth=2, label=f'y = {a:.2f} + {b:.2f}x')
                
                self.ax_reg.set_xlabel('X', color=self.cores['texto'])
                self.ax_reg.set_ylabel('Y', color=self.cores['texto'])
                self.ax_reg.set_title(f'Regressão Linear (R² = {r2:.4f})', 
                                     color=self.cores['texto'])
                self.ax_reg.legend(facecolor=self.cores['bg2'], 
                                  labelcolor=self.cores['texto'])
                
                self.canvas_reg.draw()
                
        except Exception as e:
            messagebox.showerror("Erro", str(e))
            
    def _simular_decaimento(self):
        try:
            N0 = float(self.entrada_n0.get())
            tau = float(self.entrada_tau.get())
            tmax = float(self.entrada_tmax.get())
            
            # Gerar dados
            t = np.linspace(0, tmax, 20)
            N_true = N0 * np.exp(-t / tau)
            
            # Adicionar ruído Poisson
            N = np.random.poisson(N_true.astype(int)).astype(float)
            N[N < 1] = 1
            
            # Ajuste linear em ln(N)
            lnN = np.log(N)
            
            n = len(t)
            mt, mlnN = np.mean(t), np.mean(lnN)
            stt = np.sum((t - mt)**2)
            stlnN = np.sum((t - mt) * (lnN - mlnN))
            
            b = stlnN / stt
            a = mlnN - b * mt
            
            tau_fit = -1 / b
            N0_fit = np.exp(a)
            
            lnN_pred = a + b * t
            ssr = np.sum((lnN - lnN_pred)**2)
            r2 = 1 - ssr / np.sum((lnN - mlnN)**2)
            
            texto = f"""
AJUSTE DE DECAIMENTO EXPONENCIAL
================================
ln(N) = ln(N₀) - t/τ  → Modelo Linear!

PARÂMETROS AJUSTADOS:
  N₀ = {N0_fit:.2f} (teórico: {N0:.2f})
  τ  = {tau_fit:.5f} μs (teórico: {tau:.5f} μs)
  
Erro em τ: {abs(tau_fit - tau)/tau * 100:.2f}%
R² = {r2:.5f}
"""
            self.resultado_dec.delete(1.0, tk.END)
            self.resultado_dec.insert(tk.END, texto)
            
            if MATPLOTLIB_OK:
                self.ax_dec1.clear()
                self.ax_dec2.clear()
                self._config_eixo(self.ax_dec1)
                self._config_eixo(self.ax_dec2)
                
                # Gráfico 1: N vs t
                self.ax_dec1.scatter(t, N, color=self.cores['destaque'], label='Dados')
                t_fit = np.linspace(0, tmax, 100)
                self.ax_dec1.plot(t_fit, N0_fit * np.exp(-t_fit/tau_fit), 
                                 color=self.cores['sucesso'], label='Ajuste')
                self.ax_dec1.set_xlabel('Tempo (μs)', color=self.cores['texto'])
                self.ax_dec1.set_ylabel('Contagem N', color=self.cores['texto'])
                self.ax_dec1.set_title('Decaimento', color=self.cores['texto'])
                self.ax_dec1.legend(facecolor=self.cores['bg2'], 
                                   labelcolor=self.cores['texto'])
                
                # Gráfico 2: ln(N) vs t (linear!)
                self.ax_dec2.scatter(t, lnN, color=self.cores['destaque'], label='ln(N)')
                self.ax_dec2.plot(t, a + b * t, color=self.cores['sucesso'], 
                                 label=f'Ajuste Linear')
                self.ax_dec2.set_xlabel('Tempo (μs)', color=self.cores['texto'])
                self.ax_dec2.set_ylabel('ln(N)', color=self.cores['texto'])
                self.ax_dec2.set_title('Linearizado', color=self.cores['texto'])
                self.ax_dec2.legend(facecolor=self.cores['bg2'], 
                                   labelcolor=self.cores['texto'])
                
                self.fig_dec.tight_layout()
                self.canvas_dec.draw()
                
        except Exception as e:
            messagebox.showerror("Erro", str(e))
            
    def _calcular_4vetor(self):
        try:
            E = float(self.entradas_p4[0].get())
            px = float(self.entradas_p4[1].get())
            py = float(self.entradas_p4[2].get())
            pz = float(self.entradas_p4[3].get())
            
            p = np.sqrt(px**2 + py**2 + pz**2)
            pT = np.sqrt(px**2 + py**2)
            m2 = E**2 - p**2
            m = np.sqrt(m2) if m2 > 0 else 0
            
            beta = p / E if E > 0 else 0
            gamma = E / m if m > 0 else 0
            
            if abs(E) > abs(pz):
                y = 0.5 * np.log((E + pz) / (E - pz))
            else:
                y = 0
                
            theta = np.arccos(pz / p) if p > 0 else 0
            eta = -np.log(np.tan(theta/2)) if theta > 0.001 else 0
            
            texto = f"""
4-VETOR RELATIVÍSTICO
=====================
Componentes:
  E  = {E:.5f} MeV
  px = {px:.5f} MeV/c
  py = {py:.5f} MeV/c
  pz = {pz:.5f} MeV/c

Propriedades:
  |p|  = {p:.5f} MeV/c  (momento)
  pT   = {pT:.5f} MeV/c  (transverso)
  m    = {m:.5f} MeV/c²  (massa invariante)
  
Cinemática:
  β = v/c = {beta:.5f}
  γ = 1/√(1-β²) = {gamma:.5f}
  y = {y:.5f}  (rapidez)
  η = {eta:.5f}  (pseudorapidez)
  
Invariante: m² = E² - p² = {m2:.5f} MeV²
"""
            self.resultado_p4.delete(1.0, tk.END)
            self.resultado_p4.insert(tk.END, texto)
            
        except Exception as e:
            messagebox.showerror("Erro", str(e))


def main():
    app = InterfacePrincipal()
    app.mainloop()


if __name__ == "__main__":
    main()
