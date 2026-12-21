# Example: your own project with the ready-made package

A small, independent CMake project that uses the package of a
[release](https://github.com/ThorstenBrach/SRCI_CLIENT_CPP/releases) with the shared library (DLL / `.so`) -
without the source code of the library. Copy the folder as a start for your own program.

The program connects to the robot controller and reads the robot data and the position.
**The robot does not move.**

## Build and run

1. Download the package for your platform and unpack it, e.g. to `C:\srci_client-1.5.8.1-win-x64`.
2. In this folder:

   ```bash
   cmake -S . -B build -DCMAKE_PREFIX_PATH=C:/srci_client-1.5.8.1-win-x64
   cmake --build build --config Release
   ```

3. Start it with the address of the PLC gateway, its port and the telegram length:

   ```bash
   build\Release\my_robot_program.exe 192.168.0.10 5000 256     # Windows
   build/my_robot_program 192.168.0.10 5000 256                 # Linux
   ```

Output (simulated robot controller):

```
srci_client 1.5.8.1, 127.0.0.1:5000, 256 byte
robot:  SRCI_PY SimRobot, firmware 1.0.0
joints: 0.00 0.00 0.00 0.00 0.00 0.00
done
```

## Notes

- On Windows the DLL must be next to the program. `CMakeLists.txt` copies it after every build. To pass the
  program on, copy `my_robot_program.exe` and `srci_client_shared.dll`; the other PC also needs the
  *Microsoft Visual C++ Redistributable*.
- `--config Debug` uses the debug DLL `srci_client_sharedd.dll` automatically.
- `-DUSE_SHARED=OFF` links the static library: one program file without the DLL.
- Visual Studio: open `build\my_robot_program.sln`.
