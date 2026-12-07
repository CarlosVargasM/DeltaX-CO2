"""Read-only Winsen MH-Z series UART capture to a local CSV.
Use only with confirmed compatible hardware. No calibration commands are sent.
"""
import argparse
import csv
import math
import time
from datetime import datetime, timezone

READ_COMMAND = bytes.fromhex("FF 01 86 00 00 00 00 00 79")

def parse_frame(frame, max_ppm=5000):
    if len(frame) != 9 or frame[:2] != bytes.fromhex("FF 86"):
        raise ValueError("Invalid response header or length")
    if (-sum(frame[1:8])) & 255 != frame[8]:
        raise ValueError("Invalid checksum")
    ppm = frame[2]*256 + frame[3]
    if not 400 <= ppm <= max_ppm:
        raise ValueError("Outside declared instrument range")
    return ppm

def main():
    p=argparse.ArgumentParser()
    p.add_argument("--port",required=True)
    p.add_argument("--out",required=True)
    p.add_argument("--temperature-c",required=True,type=float,help="Externally measured or declared temperature, not supplied by this sensor")
    p.add_argument("--pressure-hpa",required=True,type=float,help="Externally measured or declared pressure")
    p.add_argument("--interval",type=float,default=5)
    p.add_argument("--max-ppm",type=int,choices=[2000,5000,10000],default=5000)
    a=p.parse_args()
    if not all(math.isfinite(v) for v in (a.interval,a.temperature_c,a.pressure_hpa)) or a.interval<5 or a.temperature_c<=-273.15 or a.pressure_hpa<=0:
        p.error("Invalid interval, temperature or pressure")
    import serial
    with serial.Serial(a.port,9600,timeout=2,bytesize=8,parity="N",stopbits=1) as port, open(a.out,"x",newline="",encoding="utf-8") as out:
        writer=csv.writer(out)
        writer.writerow(["timestamp","co2_ppm","temperature_c","pressure_hpa"])
        out.flush()
        print("Allow the sensor to complete its manufacturer-specified warm-up before capture.")
        while True:
            try:
                port.reset_input_buffer()
                port.write(READ_COMMAND)
                ppm=parse_frame(port.read(9),a.max_ppm)
                stamp=datetime.now(timezone.utc).isoformat()
                writer.writerow([stamp,ppm,a.temperature_c,a.pressure_hpa]);out.flush()
                print(stamp,ppm,"ppm",flush=True)
            except ValueError as e:
                print("Rejected reading:",e,flush=True)
            time.sleep(a.interval)
if __name__=="__main__":
    main()
