import time
from pyocd.core.helpers import ConnectHelper
from pyocd.core.memory_map import FlashRegion, RamRegion, MemoryMap


FLM_PATH = "SNR8503x.FLM"
FLASH_START = 0x00000000 
FLASH_SIZE  = 32 * 1024
RAM_START   = 0x20000000 
RAM_SIZE    = 4 * 1024   

REG_SYS_KEY1    = 0x400000A8
REG_CLK_EN      = 0x40000080
REG_SYS_KEY2    = 0x400000D0
REG_FLASH_CFG   = 0x10000
REG_FLASH_KEY   = 0x10010
REG_FLASH_STAT  = 0x10018
REG_FLASH_ERR   = 0x10014

# def perform_chip_erase(target):
#     print("[User Script] chip erase")
    
#     target.write32(REG_SYS_KEY1, 0x7A83)      # 31363
    
#     val = target.read32(REG_CLK_EN)
#     target.write32(REG_CLK_EN, val | 0x1FF)   # &unk_1FF
    
#     target.write32(REG_SYS_KEY2, 0x8FCA)      # 36810
    
#     val = target.read32(REG_FLASH_CFG)
#     target.write32(REG_FLASH_CFG, val | 0x80008000)
    
#     print("[User Script] write Magic Key to trigger erase")
#     target.write32(REG_FLASH_KEY, 0x76543CBA) # 1985273018
    
#     timeout = 100 # prevent dead loop
#     while timeout > 0:
#         status = target.read32(REG_FLASH_STAT)
#         if status == 1:
#             break
#         time.sleep(0.05) # 50ms polling
#         timeout -= 1
#         if timeout % 10 == 0:
#             print(f"  waiting... status={status}")

#     if timeout <= 0:
#         print("[User Script] error: erase timeout")
#         return False

#     err = target.read32(REG_FLASH_ERR)
#     if err == 1:
#         print("[User Script] hardware report erase failed (Reg 0x10014 == 1)")
#         return False

#     val = target.read32(REG_FLASH_CFG)
#     target.write32(REG_FLASH_CFG, val & 0x7FFF7FFF)
    
#     print("[User Script] chip erase success")
#     return True

# def did_connect(board):
#     perform_chip_erase(board.target)

def will_connect(board):
    target = board.target
    target.memory_map = MemoryMap()
    
    new_flash = FlashRegion(
        name="custom_flash",
        start=FLASH_START,
        length=FLASH_SIZE,
        blocksize=1024, 
        page_size=256,
        erased_byte_value=0xFF, 
        is_boot_memory=True,
        flm=FLM_PATH,
    )
    
    new_ram = RamRegion(name="custom_ram", start=RAM_START, length=RAM_SIZE)
    target.memory_map.add_region(new_flash)
    target.memory_map.add_region(new_ram)
