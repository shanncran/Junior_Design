import serial
import csv
import re
import time
from collections import deque

# --- Configuration ---
PORT = "COM15"   # Adjust as needed
BAUD = 9600
FILENAME = "color_data_classified.csv"
WINDOW_SIZE = 5  # rolling average window
# ---------------------

ser = serial.Serial(PORT, BAUD, timeout=1)
time.sleep(2)  # wait for Arduino to reset

r_window = deque(maxlen=WINDOW_SIZE)
b_window = deque(maxlen=WINDOW_SIZE)
y_window = deque(maxlen=WINDOW_SIZE)

yellow_R = 54.36
yellow_B = 16.12
yellow_Y = 29.52

red_R = 64.47
red_B = 11.23
red_Y = 24.11

with open(FILENAME, "w", newline="") as csvfile:
    writer = csv.writer(csvfile)
    writer.writerow(["R_avg", "B_avg", "Y_avg", "Color"])  # header

    print(f"Logging and classifying data to {FILENAME} ... (Ctrl+C to stop)")

    try:
        r = b = y = None
        while True:
            line = ser.readline().decode("utf-8").strip()
            if line:
                match = re.match(r"Raw: (\w)=(\d+\.?\d*)", line)
                if match:
                    color_char = match.group(1)
                    value = float(match.group(2))
                    if color_char == "R":
                        r = value
                    elif color_char == "B":
                        b = value
                    elif color_char == "Y":
                        y = value

                    if r is not None and b is not None and y is not None:
                        # Append to rolling windows
                        r_window.append(r)
                        b_window.append(b)
                        y_window.append(y)

                        # Compute rolling averages
                        r_avg = sum(r_window) / len(r_window)
                        b_avg = sum(b_window) / len(b_window)
                        y_avg = sum(y_window) / len(y_window)

                        red_diff = abs(red_R - r_avg) + abs(red_B - b_avg) + abs(red_Y - y_avg)
                        yellow_diff = abs(yellow_R - r_avg) + abs(yellow_B - b_avg) + abs(yellow_Y - y_avg)

                        # --- Classification logic ---
                        if r_avg < 40:
                            detected = "Blue"
                        elif red_diff < yellow_diff:
                            detected = "Red"
                        elif yellow_diff < red_diff:
                            detected = "Yellow"
                        else:
                            detected = "Unknown"
                        # -----------------------------

                        writer.writerow([r_avg, b_avg, y_avg, detected])
                        print(f"R={r_avg:.2f}, B={b_avg:.2f}, Y={y_avg:.2f} | Color: {detected}")

                        # Reset for next reading
                        r = b = y = None

    except KeyboardInterrupt:
        print("\nStopped logging.")

ser.close()
