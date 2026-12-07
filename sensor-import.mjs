import { parseCsv, number } from './csv.mjs';

const button = document.querySelector('#sensor-import');
const input = document.querySelector('#sensor-file');
const country = document.querySelector('#sensor-country');
const reference = document.querySelector('#sensor-reference');
const receipt = document.querySelector('#sensor-receipt');
let trace;

function clearReceipt() {
    trace = undefined;
    receipt.disabled = true;
}

for (const control of [input, country, reference]) control.addEventListener('input', clearReceipt);

receipt.addEventListener('click', () => {
    if (!trace) return;
    const url = URL.createObjectURL(new Blob([JSON.stringify(trace, null, 2) + '\n'], { type: 'application/json' }));
    const link = document.createElement('a');
    link.href = url;
    link.download = 'DeltaX-CO2-importacion.json';
    link.click();
    setTimeout(() => URL.revokeObjectURL(url), 1000);
});

const message = document.querySelector('#recmsg');
const required = ['timestamp', 'co2_ppm', 'temperature_c', 'pressure_hpa'];

function parseTimestamp(value, index) {
    const parts = /^(\d{4}-\d\d-\d\d)T([01]\d|2[0-3]):[0-5]\d:[0-5]\d(?:\.\d{1,3})?(?:Z|[+-]\d\d:\d\d)$/.exec(value);
    const time = parts ? Date.parse(value) : NaN;
    const calendar = parts ? new Date(parts[1] + 'T00:00:00Z') : null;
    if (!Number.isFinite(time) || calendar.toISOString().slice(0, 10) !== parts[1]) {
        throw new Error('Fecha inválida / Invalid date · ' + (index + 1));
    }
    return time;
}

button.addEventListener('click', async () => {
    button.disabled = true;
    clearReceipt();
    const selected = input.files[0];
    const site = country.value;
    const sensor = reference.value.trim();
    try {
        if (!selected || selected.size > 2_000_000) throw new Error('Selecciona un CSV de hasta 2 MB / Select a CSV up to 2 MB');
        const data = await selected.arrayBuffer();
        const content = new TextDecoder('utf-8', { fatal: true }).decode(data);
        let hash = null;
        if (globalThis.crypto?.subtle) {
            try {
                const digest = await crypto.subtle.digest('SHA-256', data);
                hash = Array.from(new Uint8Array(digest), byte => byte.toString(16).padStart(2, '0')).join('');
            } catch {
                // Import remains available if the browser cannot calculate a digest.
            }
        }
        if (selected !== input.files[0] || site !== country.value || sensor !== reference.value.trim()) return;
        const volume = vol();
        if (!(volume > 0)) throw new Error('Configura el volumen / Configure the volume');
        const source = 'CSV-' + site;
        const entries = parseCsv(content, required).map((row, i) => {
            const time = parseTimestamp(row.timestamp, i);
            const ppm = number(row, 'co2_ppm', i, { max: 1e6 });
            const temp = number(row, 'temperature_c', i, { min: -273.14 });
            const pressure = number(row, 'pressure_hpa', i, { min: 1 });
            const eq = mass(ppm, temp, pressure, volume);
            if (!Number.isFinite(eq)) throw new Error('Masa fuera de rango / Mass out of range');
            return { time, ppm, eq, temp, pressure, source, sensor: sensor || null, inputHash: hash };
        });
        const key = record => JSON.stringify([record.time, record.ppm, record.temp, record.pressure, record.source, record.sensor ?? null]);
        const seen = new Set(records.map(key));
        const fresh = entries.filter(record => {
            const identity = key(record);
            if (seen.has(identity)) return false;
            seen.add(identity);
            return true;
        });
        records = records.concat(fresh).sort((a, b) => a.time - b.time);
        render();
        if (hash) {
            trace = {
                version: 1, proyecto: 'CO2', país_iso2: site, sensor_declarado: sensor || null,
                importado_utc: new Date().toISOString(), archivo_entrada: selected.name,
                sha256_entrada: hash, volumen_m3: volume, registros_entrada: entries.length,
                registros_importados: fresh.length, registros_duplicados: entries.length - fresh.length,
            };
            receipt.disabled = false;
        }
        message.textContent = fresh.length + ' importadas / imported · ' + (entries.length - fresh.length) + ' duplicadas / duplicates';
    } catch (error) {
        message.textContent = error.message;
    } finally {
        button.disabled = false;
    }
});
