import pyads
import time

# malo = "10.234.198.62.1.1"
# ipMalo = "10.234.199.183"
ipAnna = "10.234.195.79"
anna = "10.234.195.79.1.1"
porta = pyads.PORT_TC3PLC1
plc = pyads.Connection(anna, porta, ipAnna)
seg = 1

plc.open()

posicao = [0, 1, 2, 1, 3, 4, 3, 0]
ponto = 0
plc.write_by_name("GVL.position", 0)

while(True):
    while(plc.read_by_name("GVL.robotStatus") != 1):
        anterior = ponto
        pass
    if (anterior == ponto):
        ponto += 1
    if(ponto > 7 ):
        ponto = 0
       
    if (ponto == 2):
        plc.write_by_name("GVL.gripperStatus", 1)  
    if(ponto == 5):
        plc.write_by_name("GVL.gripperStatus", 0)  
       
       
    plc.write_by_name("GVL.position", posicao[ponto])



# garra = [0, 0, 0, 1, 1, 1, 0, 0]


# ITERANDO VARIÁVEL
# plc.write_by_name("GVL.tempo", 1)

# CONTROLANDO ROBÔ
# não fazer movimento em diagonal
    # POSITION          0 -> Home | 1 -> P1 [...]
    # GRIPPER_STATUS    0 -> Abre | 1 -> Fecha
   
# plc.write_by_name("GVL.position", 2)    
# plc.write_by_name("GVL.gripperStatus", 1)      
# plc.write_by_name("GVL.position", 1)            
# plc.write_by_name("GVL.position", 3)            
# plc.write_by_name("GVL.position", 4)            
# plc.write_by_name("GVL.gripperStatus", 0)            
# plc.write_by_name("GVL.position", 3)        
# plc.write_by_name("GVL.position", 0)


# status = plc.read_by_name("GVL.RobotStatus")

# lastPosition = plc.read_by_name("GVL.position") # 0

# plc.write_by_name("GVL.position", 0)
# plc.write_by_name("GVL.gripperStatus", 0)  
# plc.write_by_name("GVL.robotStatus", 1)

# for i in posicao:
 
#     if(lastPosition != posicao[i]):
#         plc.write_by_name("GVL.robotStatus", 0)
#         plc.write_by_name("GVL.position", i)  
#         lastPosition = posicao[i]
   
   
       
#     if (i == posicao[2]):
#         plc.write_by_name("GVL.gripperStatus", 1)  
#     if(i == posicao[5]):
#         plc.write_by_name("GVL.gripperStatus", 0)  
       



ROBOTS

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



