rsvg-convert -w 1280 -h 800 --keep-aspect-ratio "dmg-background.svg" -o "dmg-background-1280.png"
rsvg-convert -w 640 -h 400 --keep-aspect-ratio "dmg-background.svg" -o "dmg-background-640.png"

sips -s format tiff dmg-background-640.png --out dmg-background-1x.tiff

sips -s format tiff dmg-background-1280.png --out dmg-background-2x.tiff

tiffutil -cathidpicheck dmg-background-1x.tiff dmg-background-2x.tiff -out dmg-background.tiff
