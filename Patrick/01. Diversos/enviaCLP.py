import pyads
 
AMS_PLC = "10.234.198.249.1.1"  # AMS do PLC
IP_PLC  = "10.234.194.21"      # IP do PLC
PORT    = 851                 # porta ADS da task PLC
while True:
    with pyads.Connection(AMS_PLC, PORT, IP_PLC) as plc:
        plc.write_by_name("GVL.variable", int(input("entre com um valor")), pyads.PLCTYPE_INT)
 