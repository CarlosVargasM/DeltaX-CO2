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

## Versión evento de cinco jornadas

- Identidad oscura y amarilla existente, encabezado compacto con el archivo de logo institucional DeltaX original (imagen WebP reducida e incrustada), plano hexagonal y gráfico conservados. Configuración y registro bajo un menú secundario; diseño adaptable.
- Configuración de fecha inicial (sin fecha inventada), cinco días consecutivos de 09:00 a 17:00 o 18:00, zona horaria Panamá por defecto y Chile opcional. Selección de acumulado de hoy, día 1–5 o evento completo.
- Lectura instantánea ppm, masa kg y tCO₂. Escala orientativa común: <800 Bueno, 800–1000 Moderado, >1000 Elevado. El valor de 1000 ppm es la referencia de 8 h indicada arriba; 800 ppm es una advertencia visual de diseño, no un umbral normativo. Las barras evalúan la lectura instantánea, no el acumulado.
- Promedio por minuto de lecturas USB durante el horario. Para masa válida se exige geometría real, temperatura y presión válidas y al menos tres lecturas de masa con condiciones constantes por minuto. Acumulado = suma de incrementos positivos de masa entre minutos consecutivos de una misma jornada, con igual volumen, temperatura y presión; nunca suma repetida de masa presente. Es una métrica de aumentos observados, no emisiones totales. No se calcula a través de interrupciones o entre jornadas; para emisiones totales se necesita balance de masa con ventilación.
- Guardado local automático del calendario, geometría y minutos, incluido el minuto en curso; recuperación al abrir el mismo archivo en el mismo navegador y perfil. No hay registros durante apagado, cierre o desconexión; no se rellenan huecos. CSV de evento incluye fecha, minuto UTC, jornada, ppm, masa, incremento y unidades. El gráfico en vivo conserva las últimas 60 lecturas; el registro de sesión USB reciente se limita a 2.000 y el CSV de evento conserva los minutos consolidados.
- Pruebas realizadas: 12 casos de calendario y acumulación, sintaxis JavaScript, IDs HTML y pruebas de interfaz con DOM simulado (incluyendo lectura USB simulada, unidades, bandas, consolidación y persistencia). Pendiente prueba física de esta versión, apariencia en el navegador real y recuperación después de reiniciar.

Para probar: descargar el index.html actualizado de la rama, abrir con Chrome o Edge, conectar por USB y configurar el evento y área. Usar siempre la misma ruta de archivo local para conservar el registro. No publicar los datos en GitHub; exportar CSV periódicamente como respaldo.
