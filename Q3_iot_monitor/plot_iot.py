import time
import importlib
import matplotlib.pyplot as plt

sensors = importlib.import_module("sensors")

x=[]; t=[]; h=[]; b=[]

plt.ion()
fig = plt.figure(figsize=(9,7))

ax1 = plt.subplot(3,1,1); ln1, = ax1.plot([], []); ax1.set_title("Temperature (C)")
ax2 = plt.subplot(3,1,2); ln2, = ax2.plot([], []); ax2.set_title("Humidity (%)")
ax3 = plt.subplot(3,1,3); ln3, = ax3.plot([], []); ax3.set_title("Battery (%)")

start = time.time(); dur = 30.0; i = 0
while time.time() - start < dur:
    T,H,B = sensors.read_sensors()
    x.append(i*2); t.append(T); h.append(H); b.append(B)
    ln1.set_data(x,t); ln2.set_data(x,h); ln3.set_data(x,b)
    ax1.relim(); ax1.autoscale_view()
    ax2.relim(); ax2.autoscale_view()
    ax3.relim(); ax3.autoscale_view()
    plt.pause(0.01)
    time.sleep(2)
    i += 1

plt.ioff()
plt.show()
