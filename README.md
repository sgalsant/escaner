# Escáner fotocopia

App web para convertir fotos de documentos en páginas limpias, como una fotocopia, y guardarlas en un PDF. Está pensada para usarla desde el móvil.

**Abrir la app: [sgalsant.github.io/escaner](https://sgalsant.github.io/escaner/)**

Toda la app está en [`index.html`](index.html). Se usa desde el navegador y también se puede instalar.

## Qué hace

- **Encuentra el papel** y corrige la perspectiva, también sobre una mesa clara. Si no acierta, se ajustan las esquinas a mano.
- **Aplana** hojas dobladas o curvadas siguiendo el contorno del papel y los renglones.
- **Endereza y gira** la página para que el texto quede horizontal y del derecho.
- **Quita sombras** y deja el fondo blanco.
- **En Fotocopia**, borra la cuadrícula o las líneas del cuaderno, repasa los bordes claros de las tablas y convierte las fotos en trama de puntos.
- **Escanea por lotes:** se eligen varias fotos y se procesan solas, una tras otra.
- **Guarda** todas las páginas en un PDF, o cada una como imagen.

## Cómo se usa

1. Pulsa **Hacer foto**, o **Elegir varias** para tomarlas de la galería.
2. Espera a que terminen de procesarse.
3. Toca una página si quieres corregirla: esquinas, giro, filtro o contraste.
4. Pulsa **Guardar PDF**.

Las páginas se pierden al cerrar la pestaña, así que guarda el PDF antes de salir.

| Filtro | Para qué sirve |
|---|---|
| Fotocopia | Texto en blanco y negro. Es el que menos ocupa en el PDF. |
| Grises | Lápiz, sellos y fotos. |
| Color | Hojas con recuadros, dibujos o tinta de color. Conserva la cuadrícula del cuaderno. |

En **Ajustes** se elige la calidad (300 o 200 ppp en A4), si los folios se ajustan a la proporción A4 y si se revisa cada foto antes de añadirla.

## Instalarla

Desde la web, la app se puede instalar en el móvil o en el ordenador. Se abre con su propio icono y, tras la primera visita, funciona sin conexión.

- **Android (Chrome, Brave, Edge):** pulsa **Instalar** en la pantalla de inicio de la app. Si no aparece el botón, usa el menú ⋮ → **Instalar aplicación** o **Añadir a pantalla de inicio**.
- **iPhone y iPad:** en Safari, **Compartir → Añadir a pantalla de inicio**.
- **Windows, macOS y Linux (Chrome, Brave, Edge):** pulsa **Instalar** o el icono de instalar de la barra de direcciones.

Las mejoras llegan solas al abrirla con conexión. Para quitarla, se desinstala como cualquier otra app.

También se puede usar sin instalar: descarga `index.html` y ábrelo con el navegador.

## Consejos para la foto

- Haz que se vean los cuatro bordes de la hoja.
- Busca luz uniforme y evita el flash.
- Acércate: cuanto más ocupe el papel en la foto, más nítido sale el texto.

## Privacidad

Las fotos se procesan en el propio dispositivo y no se envían a ningún sitio. La página sí descarga de internet la tipografía (Google Fonts) y un detector de bordes opcional (jsDelivr). Una vez descargados, quedan guardados para usarlos sin conexión; si faltan, la app funciona igual con su propio detector.

## Publicarla con GitHub Pages

En **Settings → Pages**, elige **Deploy from a branch**, la rama `main` y la carpeta `/ (root)`. Al cabo de unos minutos estará en [sgalsant.github.io/escaner](https://sgalsant.github.io/escaner/).

## Archivos

| Archivo | Contenido |
|---|---|
| `index.html` | La app completa |
| `manifest.webmanifest` | Nombre, colores e iconos para instalarla |
| `sw.js` | Copia local para funcionar sin conexión |
| `iconos/` | Iconos de la app |
| `wasm/` | Código en C de los cálculos más pesados |

## Rendimiento

Los cálculos más pesados usan WebAssembly. El binario va incluido dentro de `index.html`, y si el navegador no lo admite se usa la versión en JavaScript, con el mismo resultado. Si el dispositivo tiene al menos cuatro núcleos y 4 GB de memoria, se procesan dos páginas a la vez.

Para cambiarlo, edita `wasm/nucleo.c`, ejecuta `wasm/compilar.sh` (necesita clang y wasm-ld) y pega el resultado en base64 en la constante `WASM` de `index.html`.

## Limitaciones conocidas

- Una sombra muy dura que cruce una caja negra puede dejar un hueco blanco.
- El PDF contiene imágenes: no se puede buscar ni copiar el texto.

## Créditos

El detector de bordes opcional es [Scanic](https://github.com/marquaye/scanic). El resto del procesado está escrito en JavaScript dentro de `index.html`.
