import serial
import csv
import re

# --- Configure these ---
PORT = "COM15"   # Change if needed
BAUD = 9600
FILENAME = "blue_data.csv"
# -----------------------

# Open serial port
ser = serial.Serial(PORT, BAUD, timeout=1)
import time
time.sleep(2)  # wait for Arduino to rese

# Open CSV file
with open(FILENAME, "w", newline="") as csvfile:
    writer = csv.writer(csvfile)
    writer.writerow(["R", "B", "Y"])  # header row

    print(f"Logging data to {FILENAME} ... (Ctrl+C to stop)")

    try:
        r = b = y = None
        while True:
            line = ser.readline().decode("utf-8").strip()
            if line:
                # Parse lines like: "Raw: R=35.0"
                match = re.match(r"Raw: (\w)=(\d+\.?\d*)", line)
                if match:
                    color = match.group(1)
                    value = float(match.group(2))
                    if color == "R":
                        r = value
                    elif color == "B":
                        b = value
                    elif color == "Y":
                        y = value

                    # Once we have all three values, write a row
                    if r is not None and b is not None and y is not None:
                        writer.writerow([r, b, y])
                        print(f"R={r}, B={b}, Y={y}")
                        r = b = y = None  # reset for next set

    except KeyboardInterrupt:
        print("\nStopped logging.")

ser.close()
