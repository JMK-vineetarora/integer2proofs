# Integer {2}-Domination Proofs for Grid Graphs

This repository contains a small computer-assisted proof implementation for the integer ({2})-domination number of fixed-width grid graphs.

The main file is only one C++ program. It builds an exact finite-state model of the grid problem, checks the state reduction used in the proof, runs the resulting dynamic program, and verifies finite recurrence certificates that imply the closed formulas for infinitely many grid lengths.

The accompanying [`proof.pdf`](proof.pdf) gives the short mathematical argument turning those finite certificates into the final theorems.

## The problem

Let

[
G_{m,n}=P_m\square P_n
]

be the (m\times n) rectangular grid.

We assign each vertex a value

[
f(v)\in{0,1,2}.
]

The assignment is valid if every vertex receives at least (2) units from itself and its neighbors:

[
\sum_{u\in N[v]} f(u)\ge 2.
]

The integer ({2})-domination number is the minimum possible total weight

[
\gamma_{{2}}(G_{m,n})
=====================

\min_f\sum_{v}f(v).
]

This repository verifies the following formulas.

| Width | Verified formula                                                                                             | Range    |
| ----- | ------------------------------------------------------------------------------------------------------------ | -------- |
| (1)   | (\displaystyle \gamma_{{2}}(G_{1,n})=2\left\lceil\frac n3\right\rceil)                                       | (n\ge1)  |
| (2)   | (\displaystyle \gamma_{{2}}(G_{2,n})=n+1)                                                                    | (n\ge1)  |
| (3)   | (\displaystyle \gamma_{{2}}(G_{3,n})=\left\lfloor\frac{3n}{2}\right\rfloor+1)                                | (n\ge1)  |
| (4)   | (\displaystyle \gamma_{{2}}(G_{4,n})=2n-\left\lfloor\frac{n-9}{10}\right\rfloor)                             | (n\ge49) |
| (5)   | (\displaystyle \gamma_{{2}}(G_{5,n})=\left\lceil\frac{23n+17}{10}\right\rceil)                               | (n\ge19) |
| (6)   | (\displaystyle \gamma_{{2}}(G_{6,n})=\left\lceil\frac{41n+18}{15}\right\rceil)                               | (n\ge17) |
| (7)   | (\displaystyle \gamma_{{2}}(G_{7,n})=\left\lceil\frac{34n+24}{11}\right\rceil+\mathbf 1_{n\equiv8\pmod{11}}) | (n\ge9)  |
| (8)   | (\displaystyle \gamma_{{2}}(G_{8,n})=\left\lceil\frac{46n+32}{13}\right\rceil)                               | (n\ge19) |

Widths (3) and (4) are the two conjecture cases that motivated the project. The same finite-state method also gives the width (5)–(8) formulas above.

## The basic idea

For fixed width (m), process the grid one column at a time.

A column is a vector

[
b=(b_1,\ldots,b_m)\in{0,1,2}^m.
]

A completely literal state would remember the previous and current columns,

[
(a,b).
]

There are

[
9^m
]

such states.

But the exact old column (a) is more information than the future needs.

For each row, define the remaining demand

[
\rho_r
======

\max!\left(
0,,
2-a_r-b_{r-1}-b_r-b_{r+1}
\right),
]

where missing top and bottom entries are treated as zero.

The state used by the verifier is therefore

[
\boxed{(b,\rho)}.
]

Its meaning is simple:

* (b) is the current last column;
* (\rho_r) says how much the vertex in row (r) still needs from the next column.

If the next column is (c), it is legal exactly when

[
c_r\ge\rho_r
]

for every row.

After choosing (c), the machine moves to a new state

[
(b,\rho)\longrightarrow(c,\rho')
]

and adds the cost

[
|c|=c_1+\cdots+c_m.
]

The program exhaustively checks the local identity behind this reduction for all

[
3^5=243
]

possible local assignments.

## The dynamic program

Once the states and transitions have been constructed, the rest is an ordinary shortest-path-style dynamic program.

Let

[
d_n(s)
]

be the minimum cost of an (n)-column partial grid ending in state (s).

So (d_n) is not one number. It is the complete vector of best costs to every finite state.

One more column applies the same update every time:

[
d_{n+1}(t)
==========

\min_{s\to t}
\bigl(d_n(s)+w(s,t)\bigr).
]

A grid may end only in a state with no remaining demand,

[
\rho=0.
]

Therefore

[
\gamma_{{2}}(G_{m,n})
=====================

\min_{\rho=0} d_n(b,\rho).
]

## The finite certificates

The important computation is not merely that many consecutive numerical answers match a formula.

The program verifies an equality between the **entire** DP vectors:

[
d_{N+p}=d_N+c\mathbf 1.
]

This says that after (p) more columns, every possible boundary situation has exactly the same relative cost as before, with the same constant (c) added everywhere.

The verified certificates are:

| Width |  States | Transitions | Full-vector certificate    |
| ----- | ------: | ----------: | -------------------------- |
| 1     |       6 |          14 | (d_6=d_3+2\mathbf1)        |
| 2     |      23 |         140 | (d_7=d_5+2\mathbf1)        |
| 3     |      95 |       1,472 | (d_{19}=d_{15}+6\mathbf1)  |
| 4     |     389 |      15,412 | (d_{77}=d_{67}+19\mathbf1) |
| 5     |   1,595 |     161,572 | (d_{40}=d_{30}+23\mathbf1) |
| 6     |   6,538 |   1,693,600 | (d_{45}=d_{30}+41\mathbf1) |
| 7     |  26,802 |  17,753,984 | (d_{35}=d_{24}+34\mathbf1) |
| 8     | 109,872 | 186,116,432 | (d_{47}=d_{34}+46\mathbf1) |

Why is this enough?

The one-column update (T) satisfies

[
T(x+c\mathbf1)=T(x)+c\mathbf1.
]

Therefore, once

[
d_{N+p}=d_N+c\mathbf1
]

has been verified, the same equality propagates forever:

[
d_{n+p}=d_n+c\mathbf1
\qquad(n\ge N).
]

Taking the minimum over terminal states gives

[
\gamma_{{2}}(G_{m,n+p})
=======================

\gamma_{{2}}(G_{m,n})+c.
]

The program also checks that the proposed closed formula agrees with the exact finite values through the necessary base interval. Since the formula obeys the same recurrence, the equality follows for all later (n).

That final finite-to-infinite argument is written out in [`proof.pdf`](proof.pdf).

## Where QuotientForge fits

`qf.cpp` also contains a small generic QuotientForge implementation for finite deterministic partial weighted unary algebras.

The generic routine repeatedly separates states whenever some operation can distinguish them by:

* legality,
* output equivalence class, or
* transition cost.

As a sanity check, the raw width-(3) algebra starts with

[
729
]

literal states ((a,b)), and generic behavioral refinement reduces them to

[
85
]

classes.

There is an important distinction, though:

**the width (1)–(8) theorem verifier does not ask generic QuotientForge to discover the residual formula ((b,\rho)).**

The residual quotient is supplied mathematically and then exhaustively checked by the program. The generic `quotient(...)` routine is included to show the underlying behavioral-equivalence mechanism.

This distinction is intentional: the proof should be clear about which parts are mathematical modelling, which parts are quotienting, and which parts are finite computation.

## Building

A recent C++ compiler is enough. There are no external dependencies.

```bash
g++ -O3 -std=c++20 qf.cpp -o qf
```

Run every width:

```bash
./qf all
```

or test a single width:

```bash
./qf 3
./qf 8
```

## Expected output

A successful complete run prints:

```text
w1: 6 states, 14 edges, d[6]=d[3]+2  OK
w2: 23 states, 140 edges, d[7]=d[5]+2  OK
w3: 95 states, 1472 edges, d[19]=d[15]+6  OK
w4: 389 states, 15412 edges, d[77]=d[67]+19  OK
w5: 1595 states, 161572 edges, d[40]=d[30]+23  OK
w6: 6538 states, 1693600 edges, d[45]=d[30]+41  OK
w7: 26802 states, 17753984 edges, d[35]=d[24]+34  OK
w8: 109872 states, 186116432 edges, d[47]=d[34]+46  OK
```

If any state count, transition count, formula value, local quotient check, or full-vector recurrence fails, the program terminates with an error instead.

## Repository contents

```text
qf.cpp      compact verifier and QuotientForge implementation
proof.pdf   short mathematical proof using the verified certificates
```

The code is intentionally kept small enough that the entire proof computation can be read rather than treated as a black box.

## What is being trusted?

This is a computer-assisted proof, not a formally verified proof kernel.

The main trust assumptions are:

* the mathematical interpretation of the state and transition rules;
* the residual-state lemma;
* the C++ implementation;
* the compiler, runtime, and hardware.

The program reduces the computational part as far as possible to exhaustive finite checks and exact integer arithmetic.

The point of the repository is not to replace the mathematical proof with a large numerical experiment. It is to provide a small finite certificate whose correctness forces the infinite result.
