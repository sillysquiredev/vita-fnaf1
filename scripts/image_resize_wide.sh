#!/bin/bash

rm -rf resized

mkdir resized

parallel magick {} -resize 1210x544! resized/{/} ::: *.png

pngquant resized/*.png

for f in resized/*-fs8.png; do
    newname=$(basename "$f" | sed 's/-fs8//')
    cp "$f" "./$newname"
done

rm -rf resized
