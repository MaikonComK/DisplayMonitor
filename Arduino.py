import wmi
import serial
import time

arduino = serial.Serial('COM6', 9600)
time.sleep(2)

w = wmi.WMI(namespace="root\\LibreHardwareMonitor")

# Mapeia sensores relevantes uma vez
sensor_map = {
    "cpu_temp": None,
    "gpu_temp": None,
    "cpu_load": None,
    "gpu_load": None,
}

# Cria um dicionário de nomes para facilitar busca
sensor_names = {
    "cpu_temp": ["Core (Tctl/Tdie)"],
    "gpu_temp": ["GPU Core"],
    "cpu_load": ["CPU Core Max", "CPU Total"],
    "gpu_load": ["GPU Core"],
}

while True:
    for sensor in w.Sensor():
        if sensor.SensorType == u'Temperature':
            if sensor.Name in sensor_names["cpu_temp"]:
                sensor_map["cpu_temp"] = int(sensor.Value)
            elif sensor.Name in sensor_names["gpu_temp"]:
                sensor_map["gpu_temp"] = int(sensor.Value)

        elif sensor.SensorType == u'Load':
            if sensor.Name in sensor_names["cpu_load"]:
                sensor_map["cpu_load"] = int(sensor.Value)
            elif sensor.Name in sensor_names["gpu_load"]:
                sensor_map["gpu_load"] = int(sensor.Value)

    # Só envia se todos os valores foram lidos
    if all(v is not None for v in sensor_map.values()):
        msg = "{cpu_temp},{gpu_temp},{cpu_load},{gpu_load}\n".format(**sensor_map)
        arduino.write(msg.encode())
    else:
        print("Não consegui ler sensores")

    time.sleep(2)