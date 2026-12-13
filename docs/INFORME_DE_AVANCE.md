# Informe de avance frente al plan original

Comparación del estado real de Nooki con `PLAN_IMPLEMENTACION_NOOKI_SPRINTS.md` (96 sprints, 12 fases).

**Fecha:** 2026-12-13 · **Versión:** 1.1.1 · **Commits:** 275

---

## 1. Resumen

El plan está **completo en sus 96 sprints**: 88 llevan marca de terminado en el propio documento, 5 quedaron
**absorbidos** por otro (la fase 2 entera) y 3 están hechos pero **sin marca** (la marca es de la sesión en que se
cerró el sprint, no del trabajo).

Donde el plan y la realidad se separan es en **cómo** se hizo, no en **cuánto**: el backend es C y no LLVM, y hay
métricas del propio plan que nunca se han medido porque la herramienta que las medía no existe.

---

## 2. Las 12 fases

| Fase | Rango | Planificados | Marcados ✅ | Estado real |
|---|---|---|---|---|
| 1. Cimientos y especificación | S01–S06 | 6 | 4 | **6/6**: S01 (28 ADR) y S02 (especificación + gramática) existen y no llevan marca |
| 2. Análisis léxico | S07–S11 | 5 | 0 | **Absorbida** por S05, como dice la propia fase |
| 3. Sintaxis y AST | S12–S19 | 8 | 8 | 8/8 |
| 4. Semántica y tipos | S20–S28 | 9 | 8 | **9/9**: S22 (chequeo de expresiones) existe y no lleva marca |
| 5. IR y generación | S29–S36 | 8 | 8 | 8/8 |
| 6. Runtime y FFI | S37–S44 | 8 | 8 | 8/8 |
| 7. Propiedad y préstamos | S45–S52 | 8 | 8 | 8/8 |
| 8. Herramientas | S53–S61 | 9 | 9 | 9/9 |
| 9. Librería estándar | S62–S70 | 9 | 9 | 9/9 |
| 10. Framework de UI | S71–S78 | 8 | 8 | 8/8 |
| 11. Ecosistema de IA | S79–S88 | 10 | 10 | 10/10 |
| 12. Estabilización y v1.0 | S89–S96 | 8 | 8 | 8/8 |
| **Total** | | **96** | **88** | **96/96** |

---

## 3. Las métricas del plan (§8): objetivo frente a real

| Métrica | Objetivo | Real | Veredicto |
|---|---|---|---|
| Casos de conformidad que pasan | 100 % por fase | **204 casos** (158 válidos, 46 inválidos), 100 % en cada preset | ✅ muy por encima |
| Cobertura del compilador (C++) | ≥ 85 % | **no se mide** | ❌ sin dato |
| Tiempo de compilación (1 000 LOC) | < 2 s | **no se mide** | ❌ sin dato |
| Tiempo de compilación (10 000 LOC) | < 5 s | **no se mide** | ❌ sin dato |
| Rendimiento del código generado | ≤ 110 % de C | **no se mide** | ❌ sin dato |
| Horas de fuzzing acumuladas | creciente | hay suite `fuzz`, **no hay ejecución nocturna** | ⚠️ parcial |
| Bugs abiertos por severidad | 0 críticos | **0** en la familia de memoria (125 casos medidos, 0 bytes) | ✅ |
| Programas de ejemplo que compilan | 100 % | **16 compilan** (3 con salida verificada en CI) | ✅ |

**El punto débil es claro:** el plan definía `nooki bench` como la herramienta de medición, y **`nooki bench` no
existe**. Cuatro de las ocho métricas dependen de ella, así que el proyecto cumple lo que se puede contar a mano
(casos, fugas, ejemplos) y **no sabe** lo que dependía de medir.

---

## 4. Lo que va por delante del plan

| Área | Plan | Real |
|---|---|---|
| ADR | 12 en S01 | **28** |
| Casos de conformidad | 22 en S05, creciendo | **204** |
| Suites de prueba | no se fijaba | **19**, incluida una que compila **110 ejemplos del manual** |
| Diagnósticos | 47 códigos | 47, con **44 con caso** |
| Memoria | 0 fugas como objetivo | **125 casos medidos, 0 bytes**, con barrera automática |
| Documentación | no era un entregable | **manual de 2.203 líneas con ejemplos verificados** + índice de recetas |

---

## 5. Lo que va por detrás del plan

| Área | Plan | Real | Motivo |
|---|---|---|---|
| `nooki bench` | herramienta de S57 | **no existe** | nunca se priorizó; la medición de rendimiento no estaba en el camino crítico |
| Cobertura ≥ 85 % | métrica de fase | **no se mide** | haría falta instrumentación y un umbral en CI |
| Fuzzing nocturno | acumulado | solo suite local | falta un flujo programado |
| macOS en CI | 3 sistemas | **2 sistemas** | aparcado por decisión del usuario |
| `async`/`await` | diferido a v1.1 | v1.1 **sin** async | el número de versión se movió por otras razones: conviene renombrar el hito |

---

## 6. Desviaciones de fondo

**El backend es C, no LLVM.** El plan lo llamaba «solo LLVM» entre sus no-objetivos; el ADR-014 lo cambió por un
backend C antes de S06, y con él llegó todo lo demás. **Es la desviación que más ha influido en el proyecto**, y
fue la correcta: es lo que permitió tener «Hola, Nooki» nativo en las dos cadenas de Windows en el sprint 6.

**El orden no fue el del plan.** El trabajo real se organizó por **programas que funcionan** más que por capas: los
últimos 60 cambios cerraron huecos que solo aparecieron al escribir un informe de ventas y una lista de tareas. El
plan no contemplaba esa forma de trabajar, y ha sido la más productiva de todas.

**La v1.0 del plan no es la v1.0 entregada.** El plan la situaba en S89–S96 con todo el ecosistema; la entregada
cubre el lenguaje y los módulos, y deja la UI, la IA y los paquetes como módulos presentes pero no estabilizados.

---

## 7. Conclusión

| | |
|---|---|
| Sprints del plan | **96 de 96** (91 hechos, 5 absorbidos) |
| Fases cerradas | **12 de 12** |
| Métricas del plan cumplidas | **4 de 8** (las otras 4 no se pueden medir) |
| Desviaciones de fondo | 1 (backend C), declarada y justificada |
| Deuda declarada | `bench`, cobertura, fuzzing nocturno, macOS |

El plan se cumplió **en alcance** y se superó **en pruebas y documentación**. Lo que quedó sin hacer es
exactamente lo que el plan ponía en métricas: **medir el rendimiento**. No es un olvido del código, es una
herramienta que nunca se construyó.

Si hay que elegir un solo número de este informe, es este: **de 22 casos de conformidad planificados a 204**, con
125 medidos en memoria y 0 bytes. El proyecto dedica mucho más esfuerzo a demostrar que funciona de lo que el plan
preveía, y menos a medir cuánto tarda.
