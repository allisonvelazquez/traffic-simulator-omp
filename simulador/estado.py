import threading
import time

#Variables globales
corriendo = True 
pausado = False 
velocidad = 1.0
tiempo = 0.0 #Reloj de la simulación
orden_llegada = [] #Lista para almacenar el orden de llegada de lo vehiculos
lock_llegada = threading.Lock() #asegurar la lista

#Función de espera, control de pausa y velocidad
def dormir(segundos):
    #Duerme a un hilo en fracciones pequeñas
    restante = segundos
    while restante > 0 and corriendo:
        while pausado and corriendo:
            time.sleep(1.0)
        if not corriendo: break
        paso = min(0.05, restante/velocidad)
        time.sleep(paso)
        restante -= paso*velocidad

#Hilo del reloj
def hilo_reloj():
    global tiempo
    anterior = time.perf_counter()
    while corriendo:
        time.sleep(0.005)
        ahora = time.perf_counter()
        if not pausado:
            tiempo += (ahora - anterior) * velocidad #se multiplica por la velocidad elegida
        anterior = ahora