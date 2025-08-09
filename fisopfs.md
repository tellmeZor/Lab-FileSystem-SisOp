# fisop-fs

Se deben explicar los distintos aspectos de diseño:
A. Las estructuras en memoria que almacenarán los archivos, directorios y sus metadatos
B. Cómo el sistema de archivos encuentra un archivo específico dado un path
C. Todo tipo de estructuras auxiliares utilizadas
D. El formato de serialización del sistema de archivos en disco (ver siguiente sección)
E. Cualquier otra decisión/información que crean relevante

######
A. Las estructuras que almacenan los archivos son: una variabale directorios que es de tipo dir_block que contiene directorios y la cantidad de directorios. Cada directorio es de tipo dir_t y este contiene su nombre, los archivos y la cantidad de archivos. Cada archivo es de tipo file_t y este contiene su nombre, el contenido,ultima fecha de modificacion, ultima fecha de acceso,su proteccion y su tamaño.
B. Se lee distinto dependiendo las '/' y si se busca un directorio o un archivo. En caso de ser un directorio si solo tiene una  '/' es el directorio base (al no poder crearse directorios en otros directorios mas que el directorio base las opciones se reducen). Si hay dos barras, se guarda en un string todo el path hasta la segunda barra (incluyendo la primera) y se chequea en los directorios guardados en que posicion se encuentra ese path para despues buscarlo. Si se busca un archivo siempre se agarra lo que hay despues de la ultima barra sin contar la barra.

C. No utilizamos estructuras auxiliares, solo las que contienen directorios y archivos.

D. La persistencia en disco es guardar toda la informacion en el archivo con un write y recuperarla con un read, sin ningun tipo de formato ni nada.

E. Tomamos como decision limitar la recursion de los directorios a 1 (no se puede crear un directorio dentro de otro a menos que sea el raiz). El directorio raiz tiene que ser '/'