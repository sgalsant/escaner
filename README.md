# Escáner fotocopia

App web para convertir fotos de documentos en páginas limpias, como una fotocopia, y guardarlas en un PDF. Está pensada para usarla desde el móvil.

**Abrir la app: [sgalsant.github.io/escaner](https://sgalsant.github.io/escaner/)**

Toda la app está en [`index.html`](index.html). Se usa desde el navegador y también se puede instalar.

## Qué hace

- **Encuentra el papel** y corrige la perspectiva, también sobre una mesa clara. Si no acierta, se ajustan las esquinas a mano.
- **Aplana** hojas dobladas o curvadas siguiendo el contorno del papel y los renglones.
- **Endereza y gira** la página para que el texto quede horizontal y del derecho.
- **Quita sombras y la marca de los pliegues** y deja el fondo blanco.
- **Arrugas dudosas:** al editar una página, el botón **Arrugas** señala las que no se atreve a borrar sola. Se tocan las que sobran o se pasa el dedo por otras; el texto se respeta salvo que se desmarque esa opción.
- **En Fotocopia**, borra la cuadrícula o las líneas del cuaderno, repasa los bordes claros de las tablas y convierte las fotos en trama de puntos.
- **Escanea por lotes:** se eligen varias fotos y se procesan solas, una tras otra.
- **Cámara continua:** muestra el contorno de la hoja en directo, avisa si falta luz o hay que acercarse y puede disparar sola en cada hoja.
- **Avisa de las fotos borrosas o lejanas** y permite repetirlas sin que la página pierda su sitio.
- **Guarda** todas las páginas en un PDF, o cada una como imagen, y las **comparte** con otras aplicaciones.
- **Conserva el documento** en el dispositivo aunque se cierre la app.
- **Google Drive:** guarda y recupera documentos completos, con las fotos originales, las páginas retocadas, el PDF y los ajustes. Se elige la cuenta y la carpeta.

## Cómo se usa

1. Pulsa **Hacer foto**, **Varias hojas seguidas** para usar la cámara continua o **Elegir varias** para tomarlas de la galería.
2. Espera a que terminen de procesarse.
3. Toca una página si quieres corregirla: esquinas, giro, filtro o contraste. En **⋯** están las demás opciones: mover, repetir la foto, guardar como imagen o borrar.
4. Ponle un nombre y pulsa **PDF** para guardarlo o **Compartir** para enviarlo por WhatsApp, Gmail u otra aplicación.

El documento se guarda en el dispositivo hasta que se pulsa **Nuevo**. El navegador puede borrarlo si se limpian sus datos, así que conviene guardar el PDF de lo importante.

## Google Drive

Cada documento es una carpeta:

```
Escáner/
  Nombre del documento/
    Originales/      las fotos tal como se hicieron
    Retocadas/       las páginas ya limpias
    Nombre del documento.pdf
    documento.json   orden de las páginas y ajustes: no lo borres, hace falta para volver a abrirlo
```

Al volver a guardar solo se suben las páginas que han cambiado. Las versiones sustituidas van a la papelera de Drive. La carpeta se puede mover dentro de Drive sin que la app la pierda.

### Conectarlo por primera vez

La app necesita un identificador de Google. Es gratis y se crea una sola vez, mejor desde un ordenador:

1. Entra en [console.cloud.google.com](https://console.cloud.google.com/) y crea un proyecto, por ejemplo «Escáner».
2. En **APIs y servicios > Biblioteca**, busca **Google Drive API** y pulsa **Habilitar**.
3. En **Google Auth Platform**, rellena los datos de la app. En **Público** elige **Externo** y después pulsa **Publicar aplicación**.
4. En **Clientes**, pulsa **Crear cliente** y elige **Aplicación web**. En **Orígenes autorizados de JavaScript** escribe `https://sgalsant.github.io`, sin barra final ni nada detrás.
5. Copia el **ID de cliente**, que acaba en `.apps.googleusercontent.com`, y pégalo en la app: **Ajustes > Cuenta y carpeta de Google Drive**.

Los nombres de los menús pueden variar un poco. El ID de cliente no es una contraseña. El *secreto* de cliente no se usa: no lo pegues en ningún sitio.

La app pide el permiso `drive.file`: solo ve los archivos que ha creado ella, no el resto del Drive. El acceso dura una hora y no se guarda en el dispositivo. Las cuentas de un centro o una empresa pueden tener bloqueadas las aplicaciones externas.

| Filtro | Para qué sirve |
|---|---|
| Color | El inicial. Letra suave y colores del papel. Ocupa alrededor de 1 MB por página. |
| Grises | Igual, sin color. |
| Fotocopia | Blanco y negro puro. Es el que menos ocupa, pero la letra poco nítida sale más gruesa. |

En **Ajustes** se elige la calidad (300 o 200 ppp en A4), si los folios se ajustan a la proporción A4 y si cada foto se ajusta a mano antes de añadirla.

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

Las fotos se procesan y se guardan en el propio dispositivo, y no se envían a ningún sitio salvo que se compartan. La cámara solo se usa mientras está abierta en pantalla. La página sí descarga de internet la tipografía (Google Fonts) y un detector de bordes opcional (jsDelivr). Una vez descargados, quedan guardados para usarlos sin conexión; si faltan, la app funciona igual con su propio detector.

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

- El borde de una sombra muy dura puede dejar una línea tenue.
- Un pliegue interrumpido por fotos o sellos en más de media hoja puede dejar rastro.
- El PDF contiene imágenes: no se puede buscar ni copiar el texto.

## Créditos

El detector de bordes opcional es [Scanic](https://github.com/marquaye/scanic). El resto del procesado está escrito en JavaScript dentro de `index.html`.
