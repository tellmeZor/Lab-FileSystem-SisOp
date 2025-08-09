#!/bin/bash

cd prueba

echo "TEST 1: Crear directorio 'carpeta1'"
mkdir carpeta1
echo "- Al hacer ls, solo deberia aparecer 'carpeta1':"
ls

echo " Fin del TEST 1"

echo "TEST 2: Cambiar directorio a 'carpeta1'"
echo "- El directorio actual deberia ser '.../fisopfs/prueba'"
pwd
echo "- Se cambia el directorio actual a 'carpeta1'"
cd carpeta1
echo "- El directorio actual deberia ser '.../fisopfs/prueba/carpeta1'"
pwd
echo "- Al hacer ls, no deberia aparecer nada:"
ls

echo " Fin del TEST 2"

echo "TEST 3: Crear archivo 'test.txt'"
touch test.txt
echo "- Al hacer ls, deberia aparecer el nuevo archivo 'test.txt':"
ls

echo " Fin del TEST 3"

echo "TEST 4: Escritura y lectura archivo 'test.txt'"
echo "- Se escribe 'Linea 1' en el archivo"
echo "Linea 1" > test.txt
echo "- Al hacer 'cat test.txt', deberia aparecer el contenido escrito en el archivo:"
cat test.txt
echo ""

echo " Fin del TEST 4"

echo "TEST 5: Borrar archivo 'test.txt'"
echo "- Al hacer ls, solo deberia aparecer 'test.txt':"
ls
echo "- Se borra el archivo con 'rm test.txt'"
rm test.txt
echo "- Al hacer ls, no deberia aparecer nada:"
ls

echo " Fin del TEST 5"

echo "TEST 6: Cambiar directorio con pseudodirectorio '..'"
echo "- Al hacer pwd, el directorio actual deberia ser '.../fisopfs/prueba/carpeta1'"
pwd
echo "- Se cambia el directorio con 'cd ..'"
cd ..
echo "- Al hacer pwd, el directorio actual deberia ser '.../fisopfs/prueba'"
pwd

echo " Fin del TEST 6"

echo "TEST 7: Crear dos directorios mas"
echo "- Se crea el directorio 'carpeta2' con 'mkdir carpeta2'"
mkdir carpeta2
echo "- Se crea el directorio 'carpeta3' con 'mkdir carpeta3'"
mkdir carpeta3
echo "- Al hacer ls, deberian aparecer 'carpeta1', 'carpeta2' y 'carpeta3':"
ls

echo " Fin del TEST 7"


echo "TEST 8: Crear archivo 'archivo.txt' dentro del directorio 'carpeta2'"
cd carpeta2
echo "- El directorio actual debería ser '.../fisopfs/prueba/carpeta2'"
pwd

echo "- Se crea el archivo 'archivo.txt'"
touch archivo.txt

echo "- Se escribe 'Hola estoy en carpeta2' en el archivo"
echo "Hola estoy en carpeta2" > archivo.txt

echo "- Al hacer 'cat archivo.txt', debería mostrarse el contenido escrito:"
cat archivo.txt

echo "- Fin del TEST 8"
