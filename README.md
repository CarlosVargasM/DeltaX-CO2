# DeltaX CO₂ | Medir para mitigar

Plataforma independiente de DeltaX-AR para Panamá 2027. Interfaz bilingüe español/inglés, identidad visual negro y amarillo de DeltaX-AR V18.

## Primera versión
- Panel de concentración en ppm y masa estimada de CO₂ en kilogramos.
- Geometría, volumen y ocupación configurables; visualización hexagonal ilustrativa.
- Historial, registro manual y exportación CSV.
- Estimación independiente de ocupación cuando se conoce la ventilación.

## Alcance técnico
Solo la geometría y distribución del área de ejemplo son ilustrativas. Las lecturas de CO₂ pueden ingresarse manualmente o recibirse automáticamente por USB desde el MH-Z1911A conectado a la ESP32-S3; no se precargan valores ficticios. La integración SCD41 → Android → T1000-E → LoRa → Heltec → computadora y la reconstrucción automática desde fotografías todavía no están implementadas. La masa ambiental estimada no es una huella de emisiones ni equivale a créditos de carbono. El mapa no representa mediciones espaciales reales.

Abrir `index.html` localmente en Chrome o Edge de escritorio. No se activa GitHub Pages ni se modifica DeltaX-AR.

## Referencia de las bandas visuales
Autoridad del Canal de Panamá, norma 1410SAL208, Anexo C, revisión 11 (2018): 1.000 ppm (8 h). https://pancanal.com/wp-content/uploads/2019/07/1410SAL208-c.pdf
La comparación instantánea es orientativa; no constituye evaluación normativa de ocho horas. La banda en kg es una equivalencia calculada con el volumen, temperatura y presión, no un límite independiente de la norma.

## Conexión USB del dispositivo DeltaX-CO₂

1. Conectar la ESP32 mediante USB-C y cerrar el Monitor Serie de Arduino IDE y cualquier otro programa que utilice el puerto.
2. Abrir index.html en Chrome o Edge de escritorio y pulsar **Conectar sensor USB**.
3. Autorizar el puerto del dispositivo (COM3 en la prueba inicial). Se usa 115200 baudios para la salida USB; el UART interno del sensor sigue a 9600.
4. El panel admite líneas completas del firmware como `CO2: 876 ppm` dentro del rango nominal de 400–5000 ppm. Ignora mensajes incompletos, errores y lecturas fuera del rango. Los datos recibidos se identifican como USB_MH-Z1911A y actualizan el gráfico y el historial de la sesión. Si cesan las lecturas durante 15 s, se marca el valor como histórico.
5. Para estimar la masa, configurar primero un área real y revisar temperatura y presión; no se calcula masa USB con la geometría ilustrativa. Usar Guardar o Exportar CSV antes de cerrar o cambiar de área. El CSV incluye todos los registros de la sesión; los últimos 250 se muestran en tabla y los últimos 60 en gráfico.
6. Los datos permanecen en el navegador y el CSV local; no se envían a GitHub. Wi-Fi y almacenamiento remoto quedan pendientes.

Validación: nueve casos del analizador de mensajes verificados con entradas de prueba; la conexión física y el comportamiento en navegador requieren prueba con el dispositivo real. Si el navegador no permite Web Serial desde un archivo local, servir el directorio en localhost o HTTPS. No se requieren cambios al firmware que ya emite líneas CO2: N ppm.
