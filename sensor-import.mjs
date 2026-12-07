import { parseCsv, number } from './csv.mjs';

const button = document.querySelector('#sensor-import');
const input = document.querySelector('#sensor-file');
const country = document.querySelector('#sensor-country');
const message = document.querySelector('#recmsg');
const required = ['timestamp', 'co2_ppm', 'temperature_c', 'pressure_hpa'];

button.addEventListener('click', async () => {
    button.disabled = true;
    const selected = input.files[0];
    const site = country.value;
    try {
        if (!selected || selected.size > 2_000_000) throw new Error('Selecciona un CSV de hasta 2 MB / Select a CSV up to 2 MB');
        const content = await selected.text();
        if (selected !== input.files[0] || site !== country.value) return;
        const volume = vol();
        if (!(volume > 0)) throw new Error('Configura el volumen / Configure the volume');
        const source = 'CSV-' + site;
        const entries = parseCsv(content, required).map((row, i) => {
            const time = Date.parse(row.timestamp);
            if (!/^\d{4}-\d\d-\d\dT\d\d:\d\d:\d\d(?:\.\d{1,3})?(?:Z|[+-]\d\d:\d\d)$/.test(row.timestamp) ||
                !Number.isFinite(time)) throw new Error('Fecha inválida / Invalid date · ' + (i + 1));
            const ppm = number(row, 'co2_ppm', i, { max: 1e6 });
            const temp = number(row, 'temperature_c', i, { min: -273.14 });
            const pressure = number(row, 'pressure_hpa', i, { min: 1 });
            const eq = mass(ppm, temp, pressure, volume);
            if (!Number.isFinite(eq)) throw new Error('Masa fuera de rango / Mass out of range');
            return { time, ppm, eq, temp, pressure, source };
        });
        const key = record => JSON.stringify([record.time, record.ppm, record.temp, record.pressure, record.source]);
        const seen = new Set(records.map(key));
        const fresh = entries.filter(record => {
            const identity = key(record);
            if (seen.has(identity)) return false;
            seen.add(identity);
            return true;
        });
        records = records.concat(fresh).sort((a, b) => a.time - b.time);
        render();
        message.textContent = fresh.length + ' importadas / imported · ' + (entries.length - fresh.length) + ' duplicadas / duplicates';
    } catch (error) {
        message.textContent = error.message;
    } finally {
        button.disabled = false;
    }
});
