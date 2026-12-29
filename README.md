# Escáner fotocopia

App web para convertir fotos de documentos en páginas limpias, como una fotocopia, y guardarlas en un PDF. Está pensada para usarla desde el móvil.

Es un solo archivo, [`index.html`](index.html), sin instalación ni servidor.

## Qué hace

- **Encuentra el papel** y corrige la perspectiva, también sobre una mesa clara. Si no acierta, se ajustan las esquinas a mano.
- **Aplana** hojas dobladas o curvadas siguiendo el contorno del papel y los renglones.
- **Endereza y gira** la página para que el texto quede horizontal y del derecho.
- **Quita sombras** y deja el fondo blanco.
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
| Color | Hojas con recuadros, dibujos o tinta de color. |

En **Ajustes** se elige la calidad (300 o 200 ppp en A4), si los folios se ajustan a la proporción A4 y si se revisa cada foto antes de añadirla.

## Consejos para la foto

- Haz que se vean los cuatro bordes de la hoja.
- Busca luz uniforme y evita el flash.
- Acércate: cuanto más ocupe el papel en la foto, más nítido sale el texto.

## Privacidad

Las fotos se procesan en el propio dispositivo y no se envían a ningún sitio. La página sí descarga de internet la tipografía (Google Fonts) y un detector de bordes opcional (jsDelivr). Sin conexión funciona igual, con el detector propio.

## Publicarla con GitHub Pages

En **Settings → Pages**, elige **Deploy from a branch**, la rama `main` y la carpeta `/ (root)`. Al cabo de unos minutos estará en `https://sgalsant.github.io/escaner/`.

## Limitaciones conocidas

- En Fotocopia, las líneas grises muy claras pueden salir a trozos. En ese caso va mejor el filtro Color.
- Una sombra muy dura que cruce una caja negra puede dejar un hueco blanco.
- El PDF contiene imágenes: no se puede buscar ni copiar el texto.

## Créditos

El detector de bordes opcional es [Scanic](https://github.com/marquaye/scanic). El resto del procesado está escrito en JavaScript dentro de `index.html`.
