# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) · **Español** ·
[Italiano](README.it-IT.md) · [Português](README.pt-PT.md) · [Polski](README.pl-PL.md) ·
[Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) · [Suomi](README.fi-FI.md) ·
[Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) · [Svenska](README.sv-SE.md) ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Personalización nativa de Windows.

## Uso

Ejecute Pilox.exe. Pilox se ejecuta en el área de notificación. Haga clic con el botón derecho en su icono
para abrir el menú.

Configuración · Ayuda · Acerca de · Salir

Opciones activadas por defecto en Windows 11: Alt+Tab al estilo de Windows 10; Esquinas de ventana cuadradas;
Barra de tareas compacta; Menú Inicio compacto; Menús contextuales inmersivos de Windows 10; Ocultar archivos
y carpetas que empiezan por un punto. Apariencia de las ventanas: Sistema.

## Configuración

- **Ventanas:** Alt+Tab al estilo de Windows 10; Esquinas de ventana cuadradas; Apariencia de las ventanas.
- **Barra de tareas:** Barra de tareas compacta; Usar el control de volumen retro; Animar la flecha de iconos
  ocultos.
- **Menú Inicio:** Menú Inicio compacto; Desactivar el desplazamiento suave; Mostrar siempre las barras de
  desplazamiento; Ofrecer siempre abrir la ubicación del archivo; Icono de Configuración.
- **Explorador:** Menús contextuales inmersivos de Windows 10; Ocultar archivos y carpetas que empiezan por un
  punto; Ocultar título e icono del Explorador.
- **General:** Idioma de la aplicación; Guardar la configuración en XML; Iniciar con Windows; Advertir de
  cambios sin guardar; Importar XML…; Exportar XML…

**Guardar:** Guarda las opciones y cierra la ventana antes de activarlas.

**Cancelar:** Descarta los cambios que aún no se han aplicado.

**Aplicar:** Guarda las opciones y mantiene la ventana abierta.

Los errores de activación no borran las opciones guardadas.

La pestaña seleccionada y el estado de las ventanas se guardan en el almacenamiento elegido. La rueda sobre
los encabezados de pestañas desbordados los desplaza sin cambiar la pestaña seleccionada.

## Ventanas

### Alt+Tab al estilo de Windows 10

Selector Alt+Tab independiente con vistas previas. La primera activación importa los ajustes del selector de
ExplorerPatcher. Al desactivarlo se restaura el selector anterior.

### Esquinas de ventana cuadradas

Pilox utiliza la API pública de DWM y un hook de eventos de ventana. Si una aplicación restablece su
preferencia, se corrige en la siguiente comprobación, realizada cada segundo. Los cambios solo existen en
memoria; no se modifican archivos de Windows. Al desactivar se restauran las preferencias anteriores. Tras un
cierre forzado, vuelva a abrir las aplicaciones afectadas.

### Apariencia de las ventanas

1. Sistema
2. Barras de título sin tema
3. Títulos de Windows Basic
4. Títulos de Windows Standard
5. Títulos de Windows Classic

«Sistema» restaura el marco del sistema. «Títulos de Windows Basic», «Títulos de Windows Standard» y «Títulos
de Windows Classic» solo cambian las barras de título y los marcos, sin modificar los controles internos.

### Títulos de Windows Basic

Windows Basic excluye las consolas (PowerShell y Símbolo del sistema), Windows Terminal, las ventanas
UWP/WinUI y las que no tienen título estándar. Las ventanas de carpetas del Explorador siguen excluidas. Las
esquinas rectas siguen aplicándose a estas ventanas.

Esta opción desactiva el dibujo de marcos mediante DWM y fuerza el marco básico del sistema. No cambia los
estilos de los controles ni el contenido dibujado por las aplicaciones. Al desactivar la opción o salir de
Pilox se restaura el estado de dibujo anterior.

### Barras de título sin tema

Cambia solo las barras de título y los marcos de las ventanas. Los controles internos no cambian.

## Barra de tareas

Barra de tareas de Windows 11 con botones de 30 DIP e iconos de 16 DIP. La primera activación descarga
los símbolos correspondientes de Microsoft. Al desactivar o salir se restaura la distribución original.
Requiere Windows 11 x64.

**Usar el control de volumen retro** (Barra de tareas compacta): `[x] Windows 7`; `[ ] Windows 10`.

La ventana de progreso solo aparece al descargar archivos necesarios tras un inicio manual. Permanece oculta
cuando el Programador de tareas inicia Pilox con /startup o -startup. No aparece al reutilizar archivos
guardados.

La ventana muestra el progreso total de la descarga y una estimación del tiempo restante. La barra completa
permanece visible brevemente al finalizar la preparación.

### Animar la flecha de iconos ocultos

Al desactivarla, la flecha de iconos ocultos permanece inmóvil.

## Menú Inicio

Muestra el menú Inicio original de Windows 10 independientemente de la barra de tareas. Al desactivarlo o
salir se restaura el modo anterior. Requiere Windows 11 x64.

En el menú Inicio compacto, «Desactivar el desplazamiento suave» desactiva el desplazamiento suave con la
rueda; deje la casilla sin marcar para conservar el desplazamiento original.

### Mostrar siempre las barras de desplazamiento

Activado de forma predeterminada. En Inicio compacto, las barras necesarias permanecen visibles sin pasar el
puntero. Desactívelo para seguir el ajuste de Windows. Aplicar este cambio vuelve a cargar Inicio.

### Ofrecer siempre abrir la ubicación del archivo

Añade al menú de una aplicación un comando para abrir la ubicación de su archivo.

### Icono de Configuración

Activado de forma predeterminada. Muestra el botón original de Configuración en la columna izquierda de Inicio
compacto. Abre la misma Configuración de Windows que Win+I.

## Explorador

Menús contextuales inmersivos de Windows 10 y la ocultación del título y el icono de las ventanas de carpetas
son opciones independientes en Configuración. Ambas se guardan; la ocultación está desactivada de forma
predeterminada. Cambiarlas no modifica el modo de la barra de tareas.

### Ocultar archivos y carpetas que empiezan por un punto

Los nombres que empiezan por un punto (como .git) aparecen como ocultos en los listados. Los atributos del
disco no cambian. La opción se guarda y está activada inicialmente. Actualice la carpeta tras cambiarla;
mostrar archivos ocultos permite ver estos elementos.

Se aplica a aplicaciones gráficas que aceptan el hook, incluido el Explorador. Las consolas y los procesos
protegidos pueden quedar excluidos.

## General

### Idioma de la aplicación

Pilox ofrece 36 variantes de idioma. Seleccione el idioma en Configuración; se guardará para el próximo
inicio. Inicialmente se usa el idioma de la interfaz de Windows o, si no es compatible, el inglés de
Estados Unidos. La ayuda integrada funciona sin conexión.

### Guardar la configuración en XML

Si se activa esta opción, la configuración y las posiciones de las ventanas se guardan en
%AppData%\FortSoft\Pilox\settings.xml. De lo contrario, se guardan en el Registro de Windows.

al escribirlo se elimina HKCU\SOFTWARE\FortSoft\Pilox y al usar el registro se elimina el XML automático.

El guardado y la exportación usan UTF-8 con BOM. La importación acepta XML con o sin BOM.

La exportación guarda una copia de los ajustes en un archivo XML elegido. La importación carga y guarda los
ajustes de un archivo XML.

### Iniciar con Windows

Inicia Pilox automáticamente al iniciar sesión en Windows.

### Advertir de cambios sin guardar

Al cerrar Configuración con cambios sin guardar se pregunta si desea guardarlos. El aviso está activado de
forma predeterminada y se puede desactivar en la pestaña General.

## Ayuda

F1 — Ayuda.

En Ayuda y Acerca de, Ctrl+F abre la búsqueda, F3 y Mayús+F3 buscan la coincidencia siguiente y anterior, y
Ctrl+P abre la impresión. Windows 11 utiliza el nuevo diálogo de impresión del sistema. Cerrar estos
formularios no cierra Pilox.

La búsqueda recuerda hasta 30 expresiones y sus opciones durante la sesión actual.

## Compatibilidad

Pilox está diseñado para Windows 8, Windows Server 2012 y versiones posteriores. Algunas funciones requieren
Windows 11 x64. Las opciones no aplicables al sistema aparecen atenuadas y no están disponibles.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — opciones no disponibles: Esquinas de ventana cuadradas;
Barra de tareas; Menú Inicio; Alt+Tab al estilo de Windows 10; Menús contextuales inmersivos de Windows 10.
Opciones disponibles: Ocultar archivos y carpetas que empiezan por un punto; Sistema; Barras de título sin
tema; Títulos de Windows Basic; Títulos de Windows Standard; Títulos de Windows Classic; Ocultar título e
icono del Explorador.

## Línea de comandos

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Compilación

Abra Pilox.slnx en Visual Studio con las herramientas MSVC v145 x86/x64 y Windows SDK 10.0.26100.0, o utilice
los
comandos siguientes. El runtime enlazado estáticamente no necesita una instalación aparte. Salida:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licencia

[license.txt](../license.txt)
