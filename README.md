# Calculadora de raíces polinómicas

Este proyecto implementa un algoritmo que estima raíces reales y complejas para polinomios de cualquier grado utilizando Newton-Raphson.

---

## Requisitos

1. Tener instalado **MinGW**.
2. Tener instalado **Visual Studio Code**.
3. Instalar la extensión **C/C++** para VS Code.

---

## Clonar el repositorio

Debes tener instalado **Git**:
1. Abre una terminal (por ejemplo, `cmd`).
2. Ve a la carpeta donde deseas almacenar tu proyecto:
   ```bash
   cd "[RUTA_DE_LA_CARPETA]"
   ```
3. Clona el repositorio:
   ```bash
   git clone [URL_DEL_REPOSITORIO] "NR for polynomial roots"
   ```
4. Entra a la carpeta del proyecto:
   ```bash
   cd "NR for polynomial roots"
   ```
5. Borra el contenido git (opcional):
   ```bash
   Remove-Item -Recurse -Force .git
   ```
6. Abre Visual Studio Code:
   ```bash
   code .
   ```

---

## Estructura del proyecto

```text
NR_FORMULA/
│
├── include/        # Archivos `.h` (declaraciones)
│   ├── complexOperations.h
│   └── polynomialRoot.h
├── src/            # Archivos `.cpp` (implementación) y `main.cpp`
│   ├── complexOperations.cpp
│   ├── main.cpp
│   └── polynomialRoot.cpp
├── build/          # Ejecutables y archivos objeto
│   └── main.exe
├── libs/           # Librerías de terceros o propias
├── .vscode/        # Configuración de tareas y depuración
│   └── tasks.json
├── README.md       # Este archivo
├── LICENSE
└── .gitignore      # Ignora archivos no deseados en Git
```

---

## Compilación y ejecución

Para compilar y ejecutar, presiona:
```text
Ctrl + Shift + B
```

Esto ejecutará la tarea por defecto (`Compilar y ejecutar`) que:
* Busca los headers en `include/`.
* Compila todos los `.cpp` de `src/`.
* Genera el ejecutable `main.exe` en `build/`.
* Lanza automáticamente `main.exe`.

### Tareas disponibles

1. **Compilar proyecto**: Solo compila el código fuente.
2. **Ejecutar programa**: Ejecuta el programa previamente compilado.
3. **Compilar y ejecutar**: Secuencia completa (tarea por defecto).

---

## Uso del programa

### Ejemplo de ejecución

Al ejecutar el programa, solicitará:

1. **Grado del polinomio**: Número entero positivo.
2. **Coeficientes**: Valores desde el término independiente hasta el término de mayor grado.

```text
Introduce el grado del polinomio: 3
Introduce los coeficientes del polinomio.
Término independiente: -6
Término lineal: 11
Término cuadrático: -6
Término de grado 3: 1

Polinomio:  + 1x^3 - 6x^2 + 11x - 6

Raíces del polinomio:
Raíz 1: 1.000000
Raíz 2: 2.000000
Raíz 3: 3.000000
```

---

## Algoritmos implementados

### Método de Newton-Raphson

Para polinomios de grado superior a 2, utiliza la iteración:
```text
z(n+1) = z(n) - f(z(n)) / f'(z(n))
```

### Fórmula cuadrática

Para polinomios de segundo grado aplica:
```text
x = (-b ± √(b² - 4ac)) / 2a
```

## Fórmula lineal

Para polinomios lineales aplica:
```text
x = - b / a
```

### División polinómica

* **Raíces reales**: División sintética estándar.
* **Raíces complejas**: División por factor cuadrático.

---

## Funciones principales

### polynomialRoot.cpp
* `gradeAsignment()`: Solicita el grado del polinomio.
* `polynomialAsignment()`: Solicita los coeficientes.
* `findAllPolynomialRoots()`: Encuentra todas las raíces del polinomio.
* `newtonRaphson()`: Implementa el método iterativo de Newton-Raphson.
* `evaluatePolynomial()`: Evalúa el polinomio en un punto dado.
* `polynomialToString()`: Convierte el polinomio a formato de cadena.

### complexOperations.cpp
* `addC()`, `difC()`, `mulC()`, `divC()`: Operaciones aritméticas básicas.
* `moduleC()`: Calcula el módulo de un número complejo.
* `intPowC()`: Eleva un número complejo a una potencia entera.
* `complexToString()`: Convierte un número complejo a cadena.

---

## Limitaciones

* **Convergencia**: El método de Newton-Raphson puede no converger para polinomios mal condicionados.
* **Precisión**: Los resultados dependen de la precisión de punto flotante del sistema.
* **Raíces múltiples**: Puede presentar dificultades con raíces de multiplicidad alta.

---

## Notas

* El ejecutable final se llama `main.exe` y se encuentra en la carpeta `build/`.
* La precisión numérica se controla mediante la constante `precisionDefault`.
* El programa maneja automáticamente casos especiales como coeficientes nulos o derivadas cero.

---

## Enlaces útiles

* [Documentación de C++ (cppreference)](https://en.cppreference.com/)
* [Método de Newton-Raphson](https://en.wikipedia.org/wiki/Newton%27s_method)
* [Números complejos en C++](https://en.cppreference.com/w/cpp/numeric/complex)

---

## Licencia

Este proyecto está bajo la licencia MIT. Consulta el archivo `LICENSE` para más detalles.

---

© 2025 Adrián Navarro