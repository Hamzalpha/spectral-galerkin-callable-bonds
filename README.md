# Spectral Galerkin Pricing of Defaultable Callable Bonds

A C++ implementation of the spectral Galerkin method for pricing **defaultable callable corporate bonds** when interest rates and credit intensity are **correlated**. It accompanies the paper:

> H. Saber (2026). *A Spectral Galerkin Method for Defaultable Callable Corporate Bonds with Correlated Interest Rates and Credit Intensity.* SSRN working paper, version of 17 December 2026.

> **Status:** early development. The directory layout is in place; the pricing code is being ported from the paper's Python reference implementation.

---

## Overview

The method prices a callable corporate bond by expanding the pricing function in a basis built from the pricing operator itself, instead of on a finite-difference mesh. This turns the pricing PDE into a small system of ODEs for the expansion coefficients. The issuer's call decisions are handled by backward induction over the call dates.

Main features:

- **Two-factor reduced-form model:** a Vasicek short rate and a CIR default intensity, with Brownian correlation $\rho \in (-1, 1)$.
- **Analytic eigenbasis:** for $\rho = 0$, the pricing operator is self-adjoint in a weighted $L^2$ space and has an explicit eigenbasis of exponentially tilted Hermite × Laguerre functions.
- **Correlated Galerkin scheme:** for $\rho \neq 0$, the same basis is kept and the mixed derivative becomes a sparse tensor-product operator.
- **Block-triangular spectrum:** computing the eigenvalues of the $M^2 \times M^2$ Galerkin matrix reduces to an $M \times M$ problem.
- **Proven convergence:** a Gårding inequality holds for every $|\rho| < 1$, so the problem is well posed and both the Galerkin approximation and the discrete-call recursion converge.
- **Closed-form projections:** the payoff, coupon and recovery coefficients have explicit formulas.
- **Exact curve fitting:** deterministic shifts reproduce market OIS discount and survival curves exactly without changing the basis or the Galerkin matrix.

---

## Model

Under the risk-neutral measure $\mathbb{Q}$:

$$
\begin{aligned}
dr_t &= a(b - r_t)\,dt + \sigma_r\,dW^r_t, \\
d\lambda_t &= \kappa(\theta - \lambda_t)\,dt + \sigma_\lambda\sqrt{\lambda_t}\,dW^\lambda_t, \qquad d\langle W^r, W^\lambda\rangle_t = \rho\,dt,
\end{aligned}
$$

with the strict Feller condition $2\kappa\theta > \sigma_\lambda^2$. Because of this condition, no boundary condition is needed at $\lambda = 0$.

**Contract:** unit face value; deterministic coupons $c_j$ paid on dates $t_j$; Bermudan issuer calls at ex-coupon prices $K_j$; recovery of par $R$, paid at default.

Between contractual dates, the pre-default value $V$ solves

$$
V_t + \mathcal{L}_\rho V - (r + \lambda)V + R\lambda = 0,
$$

where $\mathcal{L}_\rho$ is the two-factor generator. Its mixed term is $\rho\sigma_r\sigma_\lambda\sqrt{\lambda}\,\partial_{r\lambda}$.

---

## Method

### 1. Reference basis ($\rho = 0$)

The operator separates as $\mathcal{H}_0 = \mathcal{H}_r \otimes I + I \otimes \mathcal{H}_\lambda$, with eigenpairs

| Factor | Eigenvalues | Eigenfunctions |
|---|---|---|
| Rate (Vasicek) | $E^r_m = b - \dfrac{\sigma_r^2}{2a^2} + ma$ | tilted Hermite $\phi_m(r) = w_r(r)\,\mathrm{He}_m\!\big((r-\bar b)/s_r\big)/\sqrt{m!}$ |
| Credit (CIR) | $E^\lambda_n = \kappa\theta q_* + n\gamma$ | tilted Laguerre $\psi_n(\lambda) \propto w_\lambda(\lambda)\,L^{(d-1)}_n(\beta_1\lambda)$ |

Here $\gamma = \sqrt{\kappa^2 + 2\sigma_\lambda^2}$ and $q_* = 2/(\gamma+\kappa)$. The joint basis is $\Phi_{mn} = \phi_m\psi_n$, with eigenvalue $E_{mn} = E^r_m + E^\lambda_n$.

### 2. Correlated Galerkin system ($\rho \neq 0$)

With $M$ modes per factor and the coefficient matrix $U = (u_{mn})$:

$$
\frac{dU}{ds} = -E \odot U + \rho\,\sigma_r\sigma_\lambda\, D\,U\,C^\top + G,
$$

- $D_{mp} = -a^{-1}\delta_{mp} + s_r^{-1}\sqrt{p}\,\delta_{m,p-1}$ is the exact bidiagonal rate-derivative matrix.
- $C_{nq} = \langle \psi_n, \sqrt{\lambda}\,\psi_q' \rangle$ is computed by generalized Gauss–Laguerre quadrature with $M+2$ nodes.
- $G$ holds the recovery source coefficients, which have closed forms.

The dense $M^2 \times M^2$ matrix is never built. The eigenvalues of the full system are $\mu_{mn} = ma + \xi_n$, where the $\xi_n$ are the eigenvalues of an $M \times M$ credit block $K_M(\rho)$.

### 3. Backward induction over call dates

Starting from $V_J = 1 + c_J$ at maturity, for each earlier date:

$$
C_j = e^{-h_j\mathcal{H}_\rho}V_{j+1} + \int_0^{h_j} e^{-s\mathcal{H}_\rho}g\,ds,
\qquad
V_j = c_j + \begin{cases}\min(K_j, C_j) & \text{call date}\\ C_j & \text{otherwise}\end{cases}
$$

Each interval is propagated with the tensor ODE above, solved by an adaptive DOP853 integrator. After every call date, the call payoff is projected back onto the basis. The minimum $\min(K_j, C_j)$ is the only nonlinear step that needs numerical quadrature.

> **Note:** propagating with the correlated eigenvectors directly is avoided on purpose. Their condition number $\kappa_2(Q_M)$ grows from about $10^1$ at $M=4$ to about $10^{12}$ at $M=16$. The tensor ODE, or a robust matrix-exponential action, is the main pricing path.

---

## Benchmark results (from the paper)

The test contract is a 5-year bond with a 5% coupon paid semiannually, 40% recovery, and calls at par at years 2, 3 and 4. All parameters are synthetic.

| $a$ | $b$ | $\sigma_r$ | $\kappa$ | $\theta$ | $\sigma_\lambda$ | $r_0$ | $\lambda_0$ | $\rho$ |
|---|---|---|---|---|---|---|---|---|
| 0.15 | 0.035 | 0.01 | 0.60 | 0.025 | 0.10 | 0.03 | 0.02 | −0.5 |

| Method | Price |
|---|---|
| Spectral Galerkin, $M = 64$ | **1.0034891924** |
| Finite differences (Crank–Nicolson), Richardson-extrapolated | 1.0034891489 |
| Longstaff–Schwartz Monte Carlo, $10^6$ paths | 1.003473 ± 0.000023 |
| Spectral, independent case ($\rho = 0$) | 1.0015427377 |

- The spectral price agrees with the extrapolated finite-difference reference to about $5 \times 10^{-8}$ per unit par for $M \geq 64$.
- At $\rho = 0$, the analytic zero-coupon control ($P(0,T)\,S(0,T)$) is matched to $2.4 \times 10^{-9}$ with only 5 modes per factor.
- Moving from $\rho = 0$ to $\rho = -0.5$ changes the price by about 19.5 bp of par.

These results are the targets the C++ test suite will check against.

---

## Repository layout

```
spectral-galerkin-callable-bonds/
├── models/        # Vasicek and CIR factors, tilted Hermite/Laguerre bases, the operators H_0 and H_rho
├── instruments/   # Bond contract: coupon schedule, call schedule, call prices, recovery
├── pricing/       # Galerkin ODE propagation, backward induction, FD (Crank–Nicolson) and LSMC benchmarks
├── curves/        # Discount (OIS) and hazard curves; deterministic-shift curve fitting
├── calibration/   # Fitting model parameters to rates and CDS data
└── tests/         # Analytic controls and regression tests against the benchmark prices above
```

---

## Roadmap

- [ ] Rate and credit eigenbases with closed-form projection coefficients
- [ ] Correlated Galerkin operator ($D$, $C$ matrices) and the tensor-ODE propagator
- [ ] Callable-bond backward induction with call-payoff projection
- [ ] Crank–Nicolson finite-difference benchmark
- [ ] Longstaff–Schwartz Monte Carlo benchmark
- [ ] Deterministic-shift curve fitting
- [ ] Matched-accuracy performance comparison with finite differences, including ADI schemes
- [ ] Calibration to rates and CDS data

Open research questions from the paper:

- Pointwise and Greek convergence across the call-exercise kink
- Identifying the correlated weak solution with the Feynman–Kac price

---

## Key references

1. D. Lim, L. Li, V. Linetsky (2012). *Evaluating callable and putable bonds: An eigenfunction expansion approach.* JEDC 36(12).
2. D. Duffie, K. J. Singleton (1999). *Modeling term structures of defaultable bonds.* RFS 12(4).
3. D. Davydov, V. Linetsky (2003). *Pricing options on scalar diffusions: An eigenfunction expansion approach.* Operations Research 51(2).
4. F. A. Longstaff, E. S. Schwartz (2001). *Valuing American options by simulation: A simple least-squares approach.* RFS 14(1).
5. D. Brigo, F. Mercurio (2006). *Interest Rate Models — Theory and Practice*, 2nd ed. Springer.

See the paper for the full bibliography.

---

## Disclaimer

All parameters are synthetic. No proprietary market data, models or code from any current or former employer are used. This software is for research and education only and is not investment advice.
