import pyads as ps
import serial
import time

# Config CLP Twincat
AMS = "5.86.5.88.1.1"
PORT_CLP = 851
IP_PLC  = "172.31.1.10"  
plc = ps.Connection(AMS, PORT_CLP, IP_PLC)
plc.open()

# Config Serial
port = 'COM7'
baudrate = 115200
ser = serial.Serial(port, baudrate, timeout=1)

# Mapeamento
fecha = 100
abre  = 101
home = 99

time.sleep(2)
print("Connected to ESP32 e PLC\n")

posicao = [home, 1, abre, 2, fecha, 1, 3, 4, abre, 3, 5, 6, fecha, 5, 7, 8, abre, 7]
ponto = 0

# Status
temperatura = 0
obj_esteira = ""
obj_rampa = ""
esteira = 0

# Twincat
plc.write_by_name("GVL.position", 0, ps.PLCTYPE_INT)
plc.write_by_name("GVL.esteira", 0, ps.PLCTYPE_INT)

def ligarRobo():
    
    global ponto, esteira # Definindo como globais
    print("Ligando Robo")
    
    while(plc.read_by_name("GVL.robotStatus") != 1): # Move enquanto o status do robo for ativo
        anterior = ponto
        pass
    # Move para o próximo ponto
    if (anterior == ponto):
        ponto = ponto + 1
    if(ponto > len(posicao) ):
        ponto = 0
        
    # Código abaixo fechava/abria a garra manualmente    
    
    # # RAMPA
    # if (ponto == 2 or ponto == 8):
    #     if (obj_rampa == "FIM"):
    #         plc.write_by_name("GVL.gripperStatus", 101)  
    #     else:
    #         plc.write_by_name("GVL.gripperStatus", 100)  
    # # ESTEIRA
    # if( ponto == 4 or ponto == 6):
    #     if (obj_esteira == "OBJETO_FIM"):
    #         plc.write_by_name("GVL.gripperStatus", 101)  
    #     else:
    #         plc.write_by_name("GVL.gripperStatus", 100)  
        
    plc.write_by_name("GVL.position", posicao[ponto])
        
def verification(temperatura,obj_esteira):
    global ponto, esteira
    
    # Se a esteira estiver desligada e o objeto no fim, liga robo.
    if (esteira == 0 and obj_esteira == "OBJETO_FIM"):
        ligarRobo()
    
    # Liga a esteira caso o obj esteja no inicio e a temperatura esteja correta.
    if (temperatura < 35 and obj_esteira == "OBJETO_INICIO"):
        if (esteira == 0):
            ser.write(b'ESTEIRA_ON\n')
            esteira = 1
            print("Ligando Esteira!")
    # Caso não atenda requisitos, desliga a esteira.
    else:
        if (esteira == 1):
            ser.write(b'ESTEIRA_OFF\n')
            esteira = 0
            print("Desligando Esteira!")
    plc.write_by_name("GVL.esteira", esteira, ps.PLCTYPE_INT)

while True:
    
    while ser.in_waiting > 0:
        line = ser.readline().decode('utf-8').strip() # Leitura do Serial
        
        if line.startswith("TEMP:"):
            temperatura = int(line.split(":")[1]) # TEMP:21
        elif line.startswith("obj_esteira:"): # obj_esteira:1
            obj_esteira = line.split(":")[1]
        else:
            print("ESP32:", line)

    # Assim que receber temperatura e posição do objeto, fazer verificação
    if temperatura != 0 and obj_esteira != "":
        verification(temperatura, obj_esteira)

    time.sleep(0.1)       
        
# import serial

# baudrate = 19200
# port = 'COM7'

# ser = serial.Serial(port, baudrate, timeout=1)

# ser.write(b'hello')

# if ser.in_waiting > 0:
#     linha = ser.readline().decode('utf-8').strip()

# ser.close()
