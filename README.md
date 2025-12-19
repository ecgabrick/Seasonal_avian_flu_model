# Seasonal Avian Flu Model

This repository contains the code and files associated with the research paper:
> **Epidemic model with seasonality for avian influenza waves in humans**  by Cruzaniani *et al.*

The repository is organized to allow full reproduction of the numerical results and figures presented in the manuscript.
---
## 📂 Repository Structure
- **`main/`**
  - `main.c`  
    Main simulation code. Generates the output data file:
    - `data.dat`
  - `fig2.agr`  
    Grace file used to visualize `data.dat` and reproduce **Figure 2**.

- **`alphaXbeta.c`**
  - Generates the data file:
    - `alphaXbeta_Ih.dat`

- **`alphaXbeta.plt`**
  - Gnuplot script that processes `alphaXbeta_Ih.dat` and produces:
    - `alphaXbeta.eps`

- **`Seasonal_alpha_Figs4_5/`**
  - Source codes and Gnuplot scripts required to reproduce **Figures 4 and 5** of the manuscript.

- **`Time_dependent_beta_Fig8/`**
  - Source codes and Gnuplot scripts required to generate **Figure 8**.

- **`Final_figures/`**
  - Contains all final `.eps` figures used in the paper.

---

## ⚙️ Requirements

- C compiler (e.g., `gcc`)
- Gnuplot
- Grace (xmgrace), for `.agr` files
        
---

## 📊 Reproducibility

All numerical simulations and figures in the manuscript can be reproduced using the codes and scripts provided in this repository.

---

## 📧 Contact

For questions or further information, please contact:
**Fátima E. Cruziniani** — fatimaeliscruziniani@gmail.com
**Enrique C. Gabrick** — ecgabrick@gmail.com
