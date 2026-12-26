# NX2000 · Assembly drawing

[![NX2000 with 20–50 mm ED II zoom](preview.png)](NX2000.stl)

- [Rotate the model in GitHub](NX2000.stl). Drag to orbit and scroll to zoom. GitHub controls shading.
- [Download the standalone blueprint](https://github.com/Aderski47/OpenNX/raw/refs/heads/main/blueprint/index.html). Save as HTML and open locally. The viewer draws an orthographic mesh with hidden lines, preset views, lens separation, zoom and paper mode. It runs offline without a camera connection.
- [Print the six-view A4 set](OpenNX-Blueprint.pdf). Use Print in the viewer for a custom angle.

## Scale and scope

[Samsung body specifications](https://www.samsungmobilepress.com/media-assets/nx2000?tab=specs) give 119 × 64.5 × 35.7 mm excluding projections. The [20–50 mm ED II manual](https://manualzz.com/doc/49364744/samsung-20---50-mm-f3.5---5.6-ed-ii-standard-zoom-user-ma...) gives Ø63.2 × 39.8 mm. The drawing uses these nominal envelopes. The grip, controls, mount, optical surfaces, rear panel and details are visual estimates. No filter adapter is fitted.

The STL is a visual assembly of overlapping shells, unsuitable for fabrication or checking accessory fit. Dimensions are in millimetres. The sheets are not to scale.

Edit geometry in [index.html](index.html). Run `node export.cjs` from this directory to rebuild the binary STL from the same model. Capture the default canvas for the preview. Nothing here runs on the camera.
