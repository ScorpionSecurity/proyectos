# Lección 16 - Tablero en Node-RED

**Objetivo:** construir un tablero web (indicadores, gráfica y controles) que
muestra los datos de la placa en tiempo real y le manda órdenes, usando
Node-RED y MQTT.

En esta lección **la placa no cambia**: usa el programa de la lección 15
(o el proyecto final, lección 17). Todo el trabajo nuevo está en la computadora.

```
 ESP32 (L15/L17)  --publica telemetria-->  BROKER MQTT  -->  Node-RED  -->  Tablero web
                  <--cmd/led, cmd/brillo--               <--  botones, deslizadores
```

## 1. Instalar Node-RED (una sola vez)

1. Instala **Node.js LTS** desde nodejs.org.
2. En una terminal: `npm install -g --unsafe-perm node-red`
3. Ejecuta `node-red` y abre `http://localhost:1880` en el navegador.
4. Menú (☰) → **Manage palette** → pestaña **Install** → busca
   `@flowfuse/node-red-dashboard` (Dashboard 2.0) e instálalo.

## 2. Elegir el broker MQTT

| Opción | Cuándo usarla | Qué poner |
| --- | --- | --- |
| `test.mosquitto.org` | Primera prueba, en casa | Ya viene así en `secretos.h` y en el flujo |
| Mosquitto en tu computadora | En el salón (más rápido y privado) | La IP de la computadora en `secretos.h` y `localhost` en el flujo |

Para instalar Mosquitto en Windows: descárgalo de mosquitto.org. Desde la
versión 2, para aceptar conexiones de la red local, agrega al archivo
`mosquitto.conf` las líneas `listener 1883` y `allow_anonymous true`.
Usa esa configuración solo en una red de confianza, como la del salón.

## 3. Importar el tablero

1. Abre `flujo_tablero_cyd.json` con el Bloc de notas y usa **Reemplazar
   todo** para cambiar `equipo1` por tu `MQTT_BASE` (por ejemplo `equipo3`).
2. En Node-RED: Menú (☰) → **Import** → pega el contenido → **Import**.
3. Si usas tu propio broker, abre cualquier nodo MQTT → lápiz junto a
   "Broker del curso" → cambia el servidor.
4. Presiona **Deploy** (arriba a la derecha).
5. Abre el tablero en `http://localhost:1880/dashboard`.

## 4. Qué contiene el flujo

| Nodo | Qué hace |
| --- | --- |
| MQTT in "Telemetria" | Recibe el JSON de la placa cada 5 s |
| Función "Separar valores" | Convierte un JSON en un mensaje por valor; omite los `null` |
| Indicadores | Temperatura y humedad con zonas de color |
| Gráfica | Temperatura y humedad de los últimos 15 minutos |
| Textos | Luz, IO35, señal WiFi, estado de la placa, alarma y microSD |
| Botones, deslizadores, texto | Publican en `cmd/led`, `cmd/brillo`, `cmd/mensaje`, `cmd/umbral` |
| Debug "Ver telemetria" | Muestra cada mensaje en la barra lateral (útil para depurar) |

El estado "en linea / desconectado" usa un mensaje retenido y el
testamento de MQTT: si desconectas la placa de golpe, el tablero muestra
"desconectado" a los pocos segundos.

## 5. Ejercicios

1. Agrega un indicador para la luz con `ui-gauge` de 0 a 100 %.
2. Con un nodo `switch`, manda un correo o un mensaje de Telegram cuando
   la temperatura pase de 30 °C.
3. Guarda la telemetría en un archivo CSV en la computadora con el nodo `file`.
4. Agrega una segunda página al tablero con los datos de otro equipo.

## Errores comunes

- **El tablero no recibe nada:** el `MQTT_BASE` de `secretos.h` y los temas del
  flujo no coinciden (revisa mayúsculas y el nombre del equipo).
- **"Connection failed to broker":** el broker no está corriendo, o un firewall
  bloquea el puerto 1883.
- **La placa conecta a WiFi pero no al broker:** usaste `localhost` en
  `secretos.h`. Para la placa, `localhost` es ella misma: escribe la IP de la
  computadora.
- **No aparecen los nodos `ui-...`:** falta instalar `@flowfuse/node-red-dashboard`.
