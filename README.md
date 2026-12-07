# DeltaX CO₂ | Medir para mitigar

Plataforma independiente de DeltaX-AR para Panamá 2027. Interfaz bilingüe español/inglés, identidad visual negro y amarillo de DeltaX-AR V18.

## Primera versión
- Panel de concentración en ppm y masa estimada de CO₂ en kilogramos.
- Geometría, volumen y ocupación configurables; visualización hexagonal ilustrativa.
- Historial, registro manual y exportación CSV.
- Estimación independiente de ocupación cuando se conoce la ventilación.

## Alcance técnico
Solo la geometría y distribución del área de ejemplo son ilustrativas. Las lecturas de CO₂ se ingresan manualmente desde el sensor; no se precargan valores ficticios. La integración SCD41 → Android → T1000-E → LoRa → Heltec → computadora y la reconstrucción automática desde fotografías todavía no están implementadas. La masa ambiental estimada no es una huella de emisiones ni equivale a créditos de carbono. El mapa no representa mediciones espaciales reales.

Abrir `index.html` localmente en un navegador. No se publica el repositorio ni se modifica DeltaX-AR.

## Referencia de las bandas visuales
Autoridad del Canal de Panamá, norma 1410SAL208, Anexo C, revisión 11 (2018): 1.000 ppm (8 h). https://pancanal.com/wp-content/uploads/2019/07/1410SAL208-c.pdf
La comparación instantánea es orientativa; no constituye evaluación normativa de ocho horas. La banda en kg es una equivalencia calculada con el volumen, temperatura y presión, no un límite independiente de la norma.

## Importación de mediciones

Sirve el directorio con `python3 -m http.server 8151` y abre `http://localhost:8151`. Configura la geometría correspondiente al lugar medido antes de importar. En Medición y registro, elige el país y carga un CSV exportado de tu sistema de captura con `timestamp,co2_ppm,temperature_c,pressure_hpa`. Usa fecha ISO 8601 con zona horaria, °C y hPa. Guarda la sesión para conservar el historial local. La importación usa el volumen configurado para calcular la masa de cada lectura.

Desde localhost o HTTPS, descarga la ficha JSON del último lote para conservar el identificador de sensor declarado, país, volumen usado, huella SHA-256 del CSV original y conteos de importación.

Indica la referencia del sensor para distinguir lotes de instrumentos distintos aunque coincidan sus lecturas. Al guardar la sesión se conserva la referencia y la huella de origen de cada lectura importada. El formato de exportación CSV permanece compatible.

## Captura UART local (Winsen MH-Z)

Se añadió un lector de solo lectura `capture_mhz_uart.py`, candidato para MH-Z1911A con adaptador USB-TTL. Requiere confirmar cableado, alimentación, niveles lógicos, variante y protocolo del equipo físico antes de conectar. No envía comandos de calibración. Con `pyserial` instalado, captura tramas válidas a CSV compatible con la importación existente; temperatura y presión son parámetros externos declarados, no mediciones de este adaptador. La captura no se integra todavía en tiempo real con la pantalla. Fuente: https://www.winsentech.com/Infrared_Carbon_Dioxide%28CO2%29_Sensor_MH-Z1911A.html. Pruebas controladas: `python -m unittest discover -s tests -p test_uart.py`. Pendiente probar con sensor físico y verificar importación y visualización. No se declara terminado.
