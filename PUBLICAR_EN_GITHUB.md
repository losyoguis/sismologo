# Publicación rápida en GitHub Pages

## Método recomendado: rama main, carpeta raíz

GitHub Pages puede publicar directamente archivos HTML, CSS y JavaScript desde una rama.

1. Crea el repositorio `sismologo-mjb`.
2. Carga todos los archivos de este paquete.
3. Confirma que `index.html` esté en la raíz.
4. Ve a:
   `Settings → Pages`
5. En **Build and deployment**:
   - Source: `Deploy from a branch`
   - Branch: `main`
   - Folder: `/ (root)`
6. Pulsa **Save**.

No necesitas npm, Node.js, Jekyll ni GitHub Actions para esta versión.

## Comprobación

Cuando GitHub Pages publique el sitio:

- Abre la URL pública.
- Comprueba que el simulador funcione.
- En Chrome/Edge verifica que aparezca `Conectar ESP32`.
- Prueba `data/ejemplo_sismograma.csv` con el botón `Importar CSV`.

## Nota Web Serial

La página debe abrirse directamente desde la URL HTTPS de GitHub Pages.
Web Serial depende además de la compatibilidad y permisos del navegador.
