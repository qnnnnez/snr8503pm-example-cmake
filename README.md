SNR8503PM 官方示例工程移植到 arm-none-eabi-gcc + cmake。

----------

## 编译

```
apt install gcc-arm-none-eabi

mkdir build
cd build
cmake -G "Ninja" "-DCMAKE_TOOLCHAIN_FILE=../arm-gcc-toolchain.cmake" ..
cmake --build .
```

## 烧录

```
apt install python3-pyocd
pyocd flash -t cortex_m --script pyocd_user.py -e chip build/firmware.bin
```

烧录时需要把 ICPCS 下拉到 GND。
另外初次烧录时，需要在 `pyocd flash ...` 按下回车的瞬间接通 5V 电源，因为原装固件启动之后会自动关闭调试功能（这部分代码在 SNR_BLDC_SNLS_V1p0_PM.lib 里面实现的，这个静态库主要起混淆作用）。
