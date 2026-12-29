#include <cstdlib>
#include <omp.h>
#include <queue>
#include <vector>

using namespace std;

//Nodo en la cola de prioridad del algoritmo A*
struct NodoHeap{
    int f; //Costo total estimado
    int i; //Índice del nodo dentro de la cuadrícula
    //Sobrecarga de '>' para ordenar de menor a mayor costo (f)
    bool operator>(const NodoHeap& x) const{
        return f > x.f;
    }
};

/*
Dirección de la circulación permitida
    0: Dobre sentido
    1: Un solo sentido (derecha y abajo)
    -1; Un solo sentido (izquierda y arriba)
*/
int sentido(int i, int n){
    if(i == 0 || i == n || i%2 == 0){
        return 0;
    }
    return (i%4 == 1) ? 1 : -1;
}

//Verifica si un desplazamiento de (r1, c1) hacia (r2, c2) respeta el sentido de la calle
bool permitido(int r1, int c1, int r2, int c2, int n){
    int dr= r2-r1; //cambio en fila
    int dc = c2-c1; //cambio en columna
    if (dr==0){ //Horizontal
        int s = sentido(r1, n);
        return (s==0 || s==dc);
    }
    else{ //Vertical
        int s = sentido(c1, n);
        return (s==0 || s==dr);
    }
}

/*
Implementación del algoritmo de búsqueda A*
Parámetros
    n: tamaño máximo de índice de la cuadrícula
    sr, sc: coordenadas de inicio
    gr, gc: coordenadas de destino
    coordenadas_salida: buffer dondes se escriben los pares de la ruta
*/
int astar(int n, int sr, int sc, int gr, int gc, int* coordenadas_salida){
    const int columnas = n+1;
    const int total = columnas*columnas;    //Total de nodos
    const int inicio = sr * columnas + sc;  //Índice del nodo inicial
    const int meta = gr * columnas + gc;    //Índice del nodo destino

    //Sí el vehículo ya se encuentra en su destino
    if (inicio == meta){
        coordenadas_salida[0]=sr;
        coordenadas_salida[1]=sc;
        return 1;
    }
    int inf_costo = 1'000'000'000;      //Representación de costo infinito
    vector<int> g(total, inf_costo);    //Costo mínimo conocido desde inicio hasta cada nodo
    vector<int> padre(total, -1);       //Nodo predecesor
    vector<unsigned char> cerrado(total, 0); //Conjunto cerrado
    priority_queue<NodoHeap, vector<NodoHeap>, greater<NodoHeap>> heap; //Cola de prioridad, extra el nodo con menor f
    const int h0 = abs(sr-gr) + abs(sc-gc); //Distancia Manhattan
    g[inicio] = 0;
    heap.push({h0, inicio});

    //Vectores de desplazamiento
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    bool encontrado = false;

    while(!heap.empty()){
        NodoHeap actual = heap.top();
        heap.pop();
        const int act = actual.i;
        if(cerrado[act]){ //Ignora si el nodo ya fue procesado
            continue;
        }
        if(act==meta){ //Detienen la búsqueda cuando alcanza la meta
            encontrado=true;
            break;
        }
        cerrado[act]=1; //Marca el nodo como visitado

        //Se convierte el índice lineal a coordenadas
        const int r =act/columnas;
        const int c=act%columnas;
        for(int d=0; d<4; d++){
            int nr = r+dr[d];
            int nc = c+dc[d];
            if(nr<0 || nr>n ||nc<0 || nc>n){continue;} //Vecino dentro de los límites de la cuadrícula
            if(!permitido(r, c, nr, nc, n)){continue;} //Sentido de la calle permitido
            int n_i = nr*columnas+nc;
            if(cerrado[n_i]){continue;}

            int tentativo = g[act]+1; //Costo de 1 para cada calle recorrida
            if(tentativo<g[n_i]){ //Si se encuentra un camino más corto, actualiza y agrega a la cola
                padre[n_i] = act;
                g[n_i]= tentativo;
                int h = abs(nr-gr)+abs(nc-gc); //Distancia Manhattan
                heap.push({tentativo + h, n_i});
            }
        }
    }
    if(!encontrado){return 0;}

    //Se reconstruye el camino desde la meta hasta el inicio siguiendo a los padres
    vector<int> camino_invertido;
    camino_invertido.reserve(total);
    int curr = meta;
    while(curr != -1){
        camino_invertido.push_back(curr);
        if(curr==inicio){break;}
        curr=padre[curr];
    }

    //Se invierte el camino para guardarlo en orden inicio->meta
    const int largo = static_cast<int>(camino_invertido.size());
    for(int k=0; k<largo; ++k){
        int nodo = camino_invertido[largo-1-k];
        coordenadas_salida[2*k] = nodo / columnas;
        coordenadas_salida[2*k + 1] = nodo % columnas;
    }
    return largo;
}

//Exportar la función como biblioteca compartida
//.dll en Windows, .so/.dylib en Unix/macOS
#if defined(_WIN32)
    #define RUTAS_API extern "C" __declspec(dllexport)
#else
    #define RUTAS_API extern "C"
#endif

//Cálculo en paralelo de las rutas para num_veh vehículos con OpenMP
RUTAS_API void calcular_rutas_omp(int n, int num_veh, const int* inicio_r, const int* inicio_c, const int* destino_r, const int* destino_c, int*longitudes, int* rutas){
    const int max_nodos = (n+1)*(n+1);
    //Disribuye las iteraciones del ciclo entre los hilos disponibles
    #pragma omp parallel for schedule(dynamic) //se balancea la carga de forma dinámica, porque cada ruta tiene diferente complejidad
    for(int i=0; i<num_veh; i++){
        //Puntero base en el arreglo exclusivo para el vehículo i
        int* destino_veh = rutas +(i * max_nodos *2);
        longitudes[i] = astar(n, inicio_r[i], inicio_c[i], destino_r[i], destino_c[i], destino_veh);
    }
}