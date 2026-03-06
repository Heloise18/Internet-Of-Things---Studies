import pyads
import time



ipAnna = "10.234.195.79"
seg = 1
# ip de quem está enviando
anna = "10.234.195.79.1.1"


porta = pyads.PORT_TC3PLC1
plc = pyads.Connection(anna, porta, ipAnna)
plc.open()
while True:
    a = int(input("Valor: "))
    plc.write_by_name("GVL.robotStatus", a)
    time.sleep(0.1)
    plc.write_by_name("GVL.robotStatus", 0)