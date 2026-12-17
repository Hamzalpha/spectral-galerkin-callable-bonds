<div align="center">

# Spectral–Galerkin Callable Bonds

**A C++ pricer for defaultable callable corporate bonds under a correlated Vasicek–CIR model**

[![Paper](https://img.shields.io/badge/paper-PDF-b31b1b?style=flat-square)](Spectral_Galerkin_Callable_Bonds_HS.pdf)
![Language](https://img.shields.io/badge/C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Status](https://img.shields.io/badge/status-early%20stage-orange?style=flat-square)

[Model](#the-model) · [Method](#the-method) · [Reference numbers](#reference-numbers) · [Layout](#repository-layout) · [Paper](Spectral_Galerkin_Callable_Bonds_HS.pdf)

</div>

---

The short rate follows a Vasicek process and the issuer's default intensity follows a CIR process, with correlation between the two. Instead of a finite-difference grid, the pricing PDE is solved with a **spectral Galerkin method** built on the exact eigenfunctions of the uncorrelated problem.

The code follows my working paper:

> H. Saber, [*A Spectral Galerkin Method for Defaultable Callable Corporate Bonds with Correlated Interest Rates and Credit Intensity*](Spectral_Galerkin_Callable_Bonds_HS.pdf), working paper, 17 December 2026.

> [!NOTE]
> The project is at an early stage. The folder structure is set up and I'm porting the Python reference implementation used for the paper.

## The model

Under the risk-neutral measure:

```math
\begin{aligned}
dr_t &= a(b - r_t)\,dt + \sigma_r\,dW^r_t \\
d\lambda_t &= \kappa(\theta - \lambda_t)\,dt + \sigma_\lambda \sqrt{\lambda_t}\,dW^\lambda_t
\end{aligned}
```

with $`d\langle W^r, W^\lambda \rangle_t = \rho\,dt`$ and $`|\rho| < 1`$. I assume the strict Feller condition $`2\kappa\theta > \sigma_\lambda^2`$, so no boundary condition is needed at $`\lambda = 0`$.

**The bond**

| Term | Specification |
|---|---|
| Face value | 1 |
| Coupons | fixed, $`c_j`$ paid at $`t_j`$, $`j = 1, \dots, J`$ |
| Call | Bermudan: the issuer can call at $`K_j`$ on some coupon dates (coupon paid either way) |
| Default | the holder receives a fraction $`R`$ of par immediately |

Between event dates the pre-default value $`V(t, r, \lambda)`$ solves

```math
V_t + \mathcal{L}_\rho V - (r + \lambda)V + R\lambda = 0
```

```math
\mathcal{L}_\rho = a(b - r)\,\partial_r + \tfrac12\sigma_r^2\,\partial_{rr} + \kappa(\theta - \lambda)\,\partial_\lambda + \tfrac12\sigma_\lambda^2\lambda\,\partial_{\lambda\lambda} + \rho\,\sigma_r\sigma_\lambda\sqrt{\lambda}\,\partial_{r\lambda}
```

The last term is the only place the correlation enters.

## The method

### 1. Uncorrelated case: an exact eigenbasis

At $`\rho = 0`$ the pricing operator splits into a rate part and a credit part, and both have explicit eigenfunctions:

| Factor | Eigenfunctions | Eigenvalues |
|---|---|---|
| Rate $`r`$ | Hermite polynomials with an exponential tilt | $`E^r_m = b - \dfrac{\sigma_r^2}{2a^2} + m\,a`$ |
| Credit $`\lambda`$ | generalised Laguerre polynomials with an exponential tilt | $`E^\lambda_n = \kappa\theta\,q_* + n\,\gamma, \quad \gamma = \sqrt{\kappa^2 + 2\sigma_\lambda^2}`$ |

Their products $`\Phi_{mn} = \phi_m \psi_n`$ form an orthonormal basis for the two-factor problem, and pricing in this basis is just exponential decay of each coefficient.

### 2. Correlated case: same basis, coupled coefficients

For $`\rho \neq 0`$ I keep the same basis. The correlation term is no longer diagonal, but it factorises into two small matrices: $`D`$ for the rate derivative (exactly bidiagonal) and $`C`$ for the credit factor (built with Gauss–Laguerre quadrature). With $`M`$ modes per factor, the $`M \times M`$ coefficient matrix $`U`$ evolves as

```math
\frac{dU}{ds} = -E \odot U + \rho\,\sigma_r\sigma_\lambda\, D\,U\,C^\top + G
```

so the full $`M^2 \times M^2`$ matrix is never built. The paper proves (via a Gårding inequality) that the problem is well posed and the Galerkin scheme converges for **every** $`|\rho| < 1`$, including the backward recursion over call dates.

Because $`D`$ is bidiagonal, the Galerkin matrix is block upper bidiagonal and its eigenvalues are $`\mu_{mn} = m\,a + \xi_n`$, where $`\xi_n`$ are the eigenvalues of a single $`M \times M`$ credit block. The eigenvalue problem drops from size $`M^2`$ to size $`M`$.

> [!WARNING]
> I still don't diagonalise the correlated matrix to step forward in time. Its eigenvector matrix is badly conditioned: $`\kappa_2(Q_M) \approx 10^{12}`$ already at $`M = 16`$.

### 3. Call dates: backward induction

Pricing runs backwards from maturity. On each interval the ODE above is integrated with DOP853. On a call date

```math
V_j = c_j + \min\left(K_j,\; C_j\right)
```

where $`C_j`$ is the continuation value, and the result is projected back onto the basis. Payoff, coupon and recovery projections have closed forms; only the call step needs numerical quadrature.

### 4. Curve fitting: deterministic shifts

A deterministic shift on each factor fits the market discount and survival curves exactly, for any $`\rho`$. The Galerkin matrix is unchanged; only scalar time functions in front of the source terms change, so curve-bucketed sensitivities reuse everything else.

## Reference numbers

The test case from the paper is a 5-year bond with a 5% coupon paid semi-annually, 40% recovery, callable at par at years 2, 3 and 4. The parameters are synthetic, not market data.

| Rate | Credit |
|:---:|:---:|
| $`a = 0.15`$ | $`\kappa = 0.60`$ |
| $`b = 0.035`$ | $`\theta = 0.025`$ |
| $`\sigma_r = 0.01`$ | $`\sigma_\lambda = 0.10`$ |
| $`r_0 = 0.03`$ | $`\lambda_0 = 0.02`$ |
| **Correlation** | $`\rho = -0.5`$ |

| Method | Price | Difference from spectral |
|---|---:|---:|
| **Spectral, 64 modes per factor** | **1.0034891924** | — |
| Finite differences, Richardson-extrapolated | 1.0034891489 | 4.4 × 10⁻⁸ |
| Least-squares Monte Carlo, 10⁶ paths | 1.003473 ± 0.000023 | within 1 s.e. |
| Spectral with $`\rho = 0`$ | 1.0015427377 | 19.5 bp of par |

- Spectral and finite-difference prices agree to about $`5 \times 10^{-8}`$ (0.00045 bp of par).
- For $`\rho = 0`$, the zero-coupon control with 5 modes per factor matches the closed-form Vasicek × CIR value to $`2.4 \times 10^{-9}`$.
- Every number was reproduced by two independently written implementations. The C++ tests will check against them.

<details>
<summary><b>Spectral convergence at ρ = −0.5</b></summary>

<br>

| Modes per factor | Joint modes | Price | vs extrapolated FD |
|---:|---:|---:|---:|
| 4 | 16 | 1.0026146950 | 8.7 × 10⁻⁴ |
| 8 | 64 | 1.0033531567 | 1.4 × 10⁻⁴ |
| 16 | 256 | 1.0034784984 | 1.1 × 10⁻⁵ |
| 32 | 1,024 | 1.0034889111 | 2.4 × 10⁻⁷ |
| 64 | 4,096 | 1.0034891924 | 4.4 × 10⁻⁸ |
| 128 | 16,384 | 1.0034891942 | 4.5 × 10⁻⁸ |

</details>

## Repository layout

| Folder | Contents |
|---|---|
| [`models/`](models) | Vasicek and CIR factors, Hermite/Laguerre bases, Galerkin matrices |
| [`instruments/`](instruments) | bond definition: coupons, call schedule, recovery |
| [`pricing/`](pricing) | backward induction, ODE propagation, FD and Monte Carlo benchmarks |
| [`curves/`](curves) | discount and hazard curves, deterministic shifts |
| [`calibration/`](calibration) | fitting parameters to rates and CDS quotes |
| [`tests/`](tests) | analytic checks and regression tests against the numbers above |

## Roadmap and open questions

- [x] Folder structure
- [ ] Port the Python reference implementation
- [ ] Regression tests against the reference numbers
- [ ] Matched-accuracy speed comparison against finite differences, including ADI schemes

Open research questions:

- Pointwise and Greek convergence across the call boundary, where the value has a kink
- Showing that the correlated weak solution equals the Feynman–Kac price
- Out-of-sample calibration to rates, CDS and, where available, credit option data

## References

1. Lim, Li and Linetsky (2012). *Evaluating callable and putable bonds: an eigenfunction expansion approach.* JEDC 36(12).
2. Duffie and Singleton (1999). *Modeling term structures of defaultable bonds.* RFS 12(4).
3. Davydov and Linetsky (2003). *Pricing options on scalar diffusions: an eigenfunction expansion approach.* Operations Research 51(2).
4. Longstaff and Schwartz (2001). *Valuing American options by simulation: a simple least-squares approach.* RFS 14(1).
5. Brigo and Mercurio (2006). *Interest Rate Models: Theory and Practice.* Springer.

The full bibliography is in the [paper](Spectral_Galerkin_Callable_Bonds_HS.pdf).

## Citing

```bibtex
@misc{saber2026spectral,
  author = {Saber, Hamza},
  title  = {A Spectral Galerkin Method for Defaultable Callable Corporate Bonds
            with Correlated Interest Rates and Credit Intensity},
  year   = {2026},
  note   = {Working paper, version of 17 December 2026},
  url    = {https://github.com/Hamzalpha/spectral-galerkin-callable-bonds}
}
```

---

<sub>All parameters here are synthetic. No proprietary data, models or code from any current or former employer are used. This software is for research only.</sub>
