# 🕵️‍♂️ Sherlock & Watson — Videojuego 2D en C++ y Qt

Videojuego 2D de plataformas y deducción desarrollado en **C++** con **Qt (QGraphicsView / QGraphicsScene / Qt Multimedia)**. El jugador controla a Sherlock Holmes y al Dr. Watson a través de dos niveles con dinámicas diferenciadas para recolectar pistas y reconstruir el orden lógico de un caso.

---

## 🎮 Niveles y Dinámica de Juego

### Nivel 1: Recolección en el Parque (Plataformas con scroll 2D)
* **Objetivo:** Recolectar las **6 pistas** distribuidas en el mapa (`2400 x 1800`) antes de que finalice el límite de **3 minutos**.
* **Personajes:** Controlas a **Sherlock**, acompañado por **Watson** como agente autónomo de apoyo (orientación hacia pistas y disparo parabólico).
* **Niveles de dificultad:**
  * **Fácil (`0`):** Plataformas verticales tipo ascensor para facilitar el recorrido.
  * **Normal (`1`):** Plataformas móviles (horizontales, verticales y diagonales) y una puerta temporizada (30 s) que debe abrirse disparando a un botón con Watson.
  * **Difícil (`2`):** Incorpora ganchos fijos y oscilatorios con física de péndulo, además de plataformas móviles y puerta temporizada.

### Nivel 2: La Oficina (Vista cenital fija y acertijo lógico)
* **Objetivo:** Controlar a **Watson** en la oficina (`800 x 600`), revisar las 6 notas en el escritorio y ordenarlas correctamente en el tablero (`1` a `6`) para resolver el caso.

---

## ⌨️ Controles

| Contexto | Tecla / Acción | Función |
| :--- | :--- | :--- |
| **Menús** | `↑` / `↓` · `Enter` · `Esc` | Navegar opciones, confirmar o regresar |
| **Nivel 1 (Sherlock)** | `A` / `D` o `←` / `→` | Caminar / impulsarse en el gancho |
| **Nivel 1 (Sherlock)** | `Shift` | Correr |
| **Nivel 1 (Sherlock)** | `W` o `↑` | Saltar / soltarse del gancho |
| **Nivel 1 (Watson)** | `E` → `1` | Pedir ubicación de la pista más cercana |
| **Nivel 1 (Watson)** | `E` → `2` + Clic izquierdo | Apuntar (mira parabólica) y disparar |
| **Nivel 2 (Watson)** | `W` / `A` / `S` / `D` o Flechas | Moverse por la oficina (`Shift` para correr) |
| **Nivel 2 (Interacción)** | `E` (cerca del mueble) | Abrir escritorio o tablero |
| **Escritorio / Tablero** | `1` – `6` · `Esc` | Leer o intercambiar notas / salir |

---

## ⚙️ Arquitectura y Requisitos Técnicos

* **POO y separación de capas:** Jerarquía propia independiente de Qt (`entidad`, `personaje`, `sherlock`, `watson`, `nivel`, `nivel1`, `nivel2`, `plataforma`, `pista`, `gancho`, `puerta`, `bala`, `notas`) separada de la interfaz gráfica (`MainWindow`). Uso de memoria dinámica (`new`/`delete`) y contenedores STL (`std::vector`, `std::array`).
* **Modelos físicos distribuidos en ambos niveles:**
  * *Nivel 1:* Gravedad en personajes, tiro parabólico en balas y predicción de trayectoria, péndulo amortiguado al sujetarse a los ganchos y movimiento oscilatorio en pistas y ganchos.
  * *Nivel 2:* Fricción cinética parametrizable (`friccion = 0.85`) para desaceleración progresiva en el piso y rebote elástico suave (`restitucion = 0.6`) al colisionar con muebles y paredes.
* **Agente inteligente (`watson`):** Estructurado en cuatro etapas explícitas:
  1. `percibir()`: recibe la posición de Sherlock y la pista más cercana.
  2. `razonar()`: evalúa distancias y decide el desplazamiento.
  3. `actuar()`: ejecuta el movimiento o responde consultas.
  4. `aprender()`: recuerda cuántas veces se consulta la misma pista para mejorar sus indicaciones (1ª consulta: dirección; 2ª: distancia aproximada en píxeles; 3ª+: coordenadas exactas).
* **Personalidad del protagonista (`sherlock`):**
  * *Eufórico* (8 s tras recoger una pista): aumenta la altura de salto (`-14.5` vs `-12.5`), pero reduce su velocidad horizontal (`70%`).
  * *Impulsivo* (4 s tras correr 3 s seguidos): incrementa su velocidad (`+2.5`), pero al soltar la tecla se desliza por inercia al frenar.
* **Manejo de excepciones:** Lanzamiento (`throw`) en la capa lógica y captura (`try`/`catch` con alertas `QMessageBox`) en `MainWindow`:
  * `std::runtime_error`: fallo al cargar hojas de sprites.
  * `std::invalid_argument`: dificultad fuera del rango `0..2` en `nivel1`.
  * `std::out_of_range`: índice fuera del rango `0..5` al seleccionar notas en `nivel2`.
* **Audio:** Música de fondo en bucle y efectos de sonido (salto y recolección de pistas) mediante `QMediaPlayer` y `QAudioOutput`.

---

## 🛠️ Requisitos y Compilación

* **Compilador:** C++17 o superior
* **Framework:** Qt 6 (módulos `Widgets` y `Multimedia`)
* **IDE recomendado:** Qt Creator

Pasos para abrir el juego
---
1. Abre la carpeta "ejecutable"
2. Doble click sobre el archivo "Juego"
---
Pasos para abrir el codigo
---
1. En QT dale en abrir un proyecto
2. Selecciona el archivo CMakelist.txt
3. Deja que QT lo configure
---

## 🎬 Multimedia y Autoría

* **Tráiler:** (https://youtu.be/VfyWk6CaPAw)
* **Video de sustentación (YouTube):** (https://youtu.be/mxCvDkdQeYw)
* **Autor:** David Castro Londoño
* **Infrome:** Dentro del repositorio se llama "Juego final info 2.pdf", tambien estan los diagramas de clase
