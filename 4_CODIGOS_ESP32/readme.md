# Tutorial: Configurar ESP32 (DOIT ESP32 DEVKIT V1) con `arduino-cli` y SimulIDE

Guía paso a paso para instalar el núcleo de ESP32 en `arduino-cli` y configurar el FQBN correcto en SimulIDE para compilar proyectos con la placa **DOIT ESP32 DEVKIT V1**.

## Requisitos previos

* **Windows 10 / 11** con conexión a internet (solo para la instalación inicial).
* **Arduino IDE 2.x** (incluye `arduino-cli.exe` integrado) o **arduino-cli** independiente.
* **SimulIDE** instalado o descomprimido en la PC.

---

## Paso 1: Ubicar `arduino-cli.exe`

Si instalaste **Arduino IDE 2.x**, `arduino-cli.exe` ya viene incluido dentro de su carpeta de instalación. La ruta típica es:

* **Instalación estándar:**
  ```text
  C:\Users\<TuUsuario>\AppData\Local\Programs\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe
  ```
* **Instalación personalizada (ejemplo):**
  ```text
  E:\OPT\ARDUINO\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe
  ```

Guarda esta ruta, ya que la usarás en los siguientes pasos.

---

## Paso 2: Instalar el núcleo (Core) de ESP32

Puedes hacerlo de cualquiera de estas dos formas (ambas instalan los paquetes en `%LOCALAPPDATA%\Arduino15` y quedan disponibles tanto para Arduino IDE como para `arduino-cli`).

### Opción A: Desde la consola (CMD) con `arduino-cli` (recomendada)

Abre **Símbolo del sistema (CMD)** y ejecuta estos 4 comandos en orden (reemplaza `RUTA` por la ubicación real de tu `arduino-cli.exe`):

1. **Inicializar la configuración** (si es una PC nueva):
   ```cmd
   "RUTA\arduino-cli.exe" config init
   ```
2. **Agregar la URL oficial de placas ESP32 (Espressif):**
   ```cmd
   "RUTA\arduino-cli.exe" config add board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. **Actualizar el índice de paquetes:**
   ```cmd
   "RUTA\arduino-cli.exe" core update-index
   ```
4. **Instalar el core de ESP32** (incluye DOIT ESP32 DEVKIT V1 y el resto de variantes):
   ```cmd
   "RUTA\arduino-cli.exe" core install esp32:esp32
   ```

### Opción B: Desde Arduino IDE 2.x

1. Abre **Arduino IDE** y ve a **Archivo → Preferencias**.
2. En **URLs adicionales de Gestor de Tarjetas**, agrega:
   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. Abre el **Gestor de Tarjetas** (**Herramientas → Placa → Gestor de Tarjetas**).
4. Busca **esp32** (de *Espressif Systems*) y haz clic en **Instalar**.

---

## Paso 3: Verificar la instalación y obtener el FQBN

En **CMD**, ejecuta:

```cmd
"RUTA\arduino-cli.exe" board listall "DOIT ESP32"
```

Si todo se instaló correctamente, verás una salida como esta:

```text
Board Name           FQBN
DOIT ESP32 DEVKIT V1 esp32:esp32:esp32doit-devkit-v1
DOIT ESPduino32      esp32:esp32:esp32doit-espduino
```

El identificador completo (**FQBN**) que necesitas para tu placa es:

```text
esp32:esp32:esp32doit-devkit-v1
```

> **Nota:** Si en otro proyecto usas otra placa ESP32, ejecuta `board listall esp32` para ver su FQBN exacto (por ejemplo, `esp32:esp32:esp32` o `esp32:esp32:esp32s3`).

---

## Paso 4: Configurar SimulIDE

1. Abre **SimulIDE** y abre o crea tu archivo `.ino` en el **Editor de Código**.
2. Haz clic en el icono de **Configuración del compilador** (*Compiler Settings*, icono de engranaje/herramientas en la barra del editor).
3. En **Tool Path / Compiler Path**, selecciona la carpeta donde está `arduino-cli.exe`.
4. En **Board**, selecciona **Custom** (si aparece el desplegable).
5. En el campo **Custom Board / Board**, escribe exactamente:
   ```text
   esp32:esp32:esp32doit-devkit-v1
   ```
6. Cierra la ventana de configuración y haz clic en **Compilar** (*Compile*).

---

## Paso 5: Probar la compilación

* **En SimulIDE:** La consola inferior debe mostrar `--fqbn=esp32:esp32:esp32doit-devkit-v1` y finalizar indicando el uso de memoria del sketch sin errores.
* **Prueba manual en CMD (opcional):**
  ```cmd
  "RUTA\arduino-cli.exe" compile --no-color --fqbn=esp32:esp32:esp32doit-devkit-v1 "RUTA\A\TU\PROYECTO\leds.ino"
  ```

---

## Consideraciones importantes

* **Espacios en rutas:** En CMD siempre encierra entre comillas dobles (`"..."`) las rutas que contengan espacios (como `Arduino IDE`). Si usas **PowerShell**, antepón `& ` antes de la primera comilla.
* **Simulación:** Esta configuración permite compilar código ESP32 desde el editor de SimulIDE, pero SimulIDE no emula el CPU del ESP32. Si necesitas simular circuitos con ESP32 sin placa física, utiliza [Wokwi](https://wokwi.com).