# spectral-galerkin-callable-bonds

C++ pricer for defaultable callable corporate bonds under a two-factor model: a Vasicek short rate and a CIR default intensity, with correlation between the two. The pricing PDE is solved with a spectral Galerkin method instead of a finite-difference grid.

It is based on my unpublished working paper, H.Saber *A Spectral Galerkin Method for Defaultable Callable Corporate Bonds with Correlated Interest Rates and Credit Intensity* (December 2026).

The project is at an early stage. The folder structure is set up and I'm porting the Python reference implementation used for the paper.

## The model

Under the risk-neutral measure:

```math
\color{#3B82F6}\begin{aligned}
dr_t &= a(b - r_t)\,dt + \sigma_r\,dW^r_t \\
d\lambda_t &= \kappa(\theta - \lambda_t)\,dt + \sigma_\lambda \sqrt{\lambda_t}\,dW^\lambda_t \\
d\langle W^r, W^\lambda \rangle_t &= {\color{#F59E0B}\rho}\,dt
\end{aligned}
```

with |ρ| < 1. I assume the strict Feller condition 2κθ > σ_λ², which means no boundary condition is needed at λ = 0.

The bond has unit face value and pays fixed coupons on a schedule. The issuer can call it on some coupon dates (Bermudan call) at a fixed price. If the issuer defaults, the holder receives a fraction R of par immediately.

Between coupon dates, the pre-default value V satisfies

```math
\color{#3B82F6}V_t + \mathcal{L}_0 V + {\color{#F59E0B}\rho\,\sigma_r \sigma_\lambda \sqrt{\lambda}\,\frac{\partial^2 V}{\partial r\,\partial\lambda}} - (r + \lambda) V + R\lambda = 0
```

where $\mathcal{L}_0$ is the generator without correlation and the orange term is the correlation term.

## How the method works

**Uncorrelated case (ρ = 0).** The pricing operator splits into a rate part and a credit part, and both have known eigenfunctions:

- rate factor: Hermite polynomials with an exponential tilt
- credit factor: generalised Laguerre polynomials with an exponential tilt

with eigenvalues

```math
\color{#3B82F6}E^r_m = b - \frac{\sigma_r^2}{2a^2} + m\,a, \qquad E^\lambda_n = \kappa\theta\, q_* + n\,\gamma, \qquad \gamma = \sqrt{\kappa^2 + 2\sigma_\lambda^2}
```

Their products give an orthonormal basis for the two-factor problem. Pricing in this basis amounts to exponential decay of each coefficient.

**Correlated case (ρ ≠ 0).** I keep the same basis. The correlation term is no longer diagonal, but it splits as a product of two small matrices: one for the rate derivative (exactly bidiagonal) and one for the credit factor (built with Gauss–Laguerre quadrature). With M modes per factor, the coefficients U (an M × M matrix) evolve as

```math
\color{#3B82F6}\frac{dU}{ds} = -E \odot U + {\color{#F59E0B}\rho\,\sigma_r \sigma_\lambda\, D\, U\, C^\top} + G
```

so the full M² × M² matrix is never built. The paper proves this scheme is well posed and converges for every |ρ| < 1.

**Call dates.** Pricing runs backwards from maturity. On each interval between dates the ODE above is integrated (DOP853). On a call date the value is

```math
\color{#3B82F6}V_j = c_j + \min\left(K_j,\; C_j\right)
```

where $c_j$ is the coupon, $K_j$ the call price and $C_j$ the continuation value, and the result is projected back onto the basis. Payoff, coupon and recovery projections have closed forms; only the call step needs numerical quadrature.

I avoid diagonalising the correlated matrix to step forward in time. Its eigenvector matrix is badly conditioned: around 10¹² already at M = 16.

**Curve fitting.** A deterministic shift on each factor fits the market discount and survival curves exactly. The Galerkin matrix is unchanged by the shift.

## Reference numbers

Test case from the paper: a 5-year bond, 5% coupon paid semi-annually, 40% recovery, callable at par at years 2, 3 and 4. The parameters are made up, not market data:

```
a = 0.15    b = 0.035    sigma_r = 0.01      r0 = 0.03
kappa = 0.60    theta = 0.025    sigma_l = 0.10    l0 = 0.02
rho = -0.5
```

| Method | Price |
|---|---|
| Spectral, 64 modes per factor | 1.0034891924 |
| Finite differences, Richardson-extrapolated | 1.0034891489 |
| Least-squares Monte Carlo, 1M paths | 1.003473 ± 0.000023 |
| Spectral with ρ = 0 (for comparison) | 1.0015427377 |

The spectral and finite-difference prices agree to about 5e-8. For ρ = 0, the zero-coupon control with 5 modes per factor matches the closed-form Vasicek × CIR value to 2.4e-9. The C++ tests will check against these numbers.

## Layout

```
models/        Vasicek and CIR factors, Hermite/Laguerre bases, Galerkin matrices
instruments/   bond definition: coupons, call schedule, recovery
pricing/       backward induction, ODE propagation, FD and Monte Carlo benchmarks
curves/        discount and hazard curves, deterministic shifts
calibration/   fitting parameters to rates and CDS quotes
tests/         analytic checks and regression tests against the numbers above
```

## Open questions

- Convergence of prices and Greeks right at the call boundary, where the value has a kink
- Showing that the correlated weak solution equals the Feynman–Kac price

## References

- Lim, Li and Linetsky (2012), *Evaluating callable and putable bonds: an eigenfunction expansion approach*, JEDC 36(12)
- Duffie and Singleton (1999), *Modeling term structures of defaultable bonds*, RFS 12(4)
- Davydov and Linetsky (2003), *Pricing options on scalar diffusions: an eigenfunction expansion approach*, Operations Research 51(2)
- Longstaff and Schwartz (2001), *Valuing American options by simulation: a simple least-squares approach*, RFS 14(1)
- Brigo and Mercurio (2006), *Interest Rate Models: Theory and Practice*, Springer

The full bibliography is in the paper.

All parameters here are synthetic. No proprietary data, models or code from any current or former employer are used. This software is for research only.
