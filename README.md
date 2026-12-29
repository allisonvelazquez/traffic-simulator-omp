# Simulador de Tráfico Urbano (Python, C++, OpenMP)
Simulación concurrente de tráfico urbano sobre una cuadrícula de 12x12 cuadras (169 intersecciones, 16 con semáforos y 480 conexiones dirigidas) utilizando rutas calculadas con el algoritmo **A*** (heurística Manhattan) y visualización en `Tkinter`. Concurrencia en Python para agentes y sincronización; y paralelismo milticore en C++12 + OpenMP usando `ctypes`.

Proyecto final de  *Programación Paralela y Concurrente* (CUCEI, UDG).

## Características del proyecto
- **Mapa y visualización:** cuadrícula con 13 calles horizontales y 13 calles verticales (tanto de doble sentido como de un solo sentido), 
- **Concurrencia y sincronización:** hilos daemon (threading.Thread) para vehículos, semáforos y reloj global, cerrojo (threading.Lock) por intersección con doble validación de semáforo para prevenir colisiones, threading.Condition. para cambios de luz.
- **Paralelismo real en C++:** cálculo A* en `rutas_omp.cpp` con OpenMP; hecho de forma dinámica (schedule(dynamic)) para la diferente complejidad de las rutas.
- **Soporte multiplataforma:** detección en `ctypes` para cargar `rutas_omp.dll` (Windows), `rutas_omp.dylib` (MacOS) o `rutas_omp.so` (Linux).
- **Metricas:** orden de llegada, tiempo total y de espera por vehículo; cruces, pico, espera acumulada y choques evitados por intersección; comparativa entre el cálculo de rutas hecho de manera secuencial vs. paralela.

## Estructura del proyecto
```text
ProyectoFinal/
├── main.py
├── rutas_omp.cpp
└── simulador/
    ├── __init__.py
    ├── config.py
    ├── estado.py
    ├── interfaz.py
    ├── modelos.py
    └── rutas.py
```

## Compilación de la librería OpenMP
Compila rutas_omp.cpp en la raíz del ProyectoFinal/ para genrar el binario.

+ **macOS(rutas_omp.dylib)**: Requiere toolchain con soporte OpenMP (como g++ de Homebrew con libomp):
```text
g++-16 -O3 -std=c++17 -fopenmp -shared -fPIC rutas_omp.cpp -o rutas_omp.dylib`
```
+ **Windows(rutas_omp.dll)**: Con MinGW-w64:
```text
g++ -O3 -std=c++17 -fopenmp -shared rutas_omp.cpp -o rutas_omp.dll
```
+ **Linux(rutas_omp.so)**: 
```text
g++ -O3 -std=c++17 -fopenmp -shared -fPIC rutas_omp.cpp -o rutas_omp.so
```

## Ejecución
```text
python main.py
```

## Autores
* Carlos Brian Prado Hernández
* Allison Lucero Velázquez Ruiz

## Notas
* No se asignan prioridades personalizadas a hilos; el orden de acceso a intersecciones depende de la contención del mutex y estado del semáforo.
* Los binarios compilados no se versionan por defecto; compilarlos local.
