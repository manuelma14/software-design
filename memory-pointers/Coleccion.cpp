/* 
Coleccion .cpp
Practical exercise 5.
Coleccion class member -and friend - function definitions .
*/

// Prática realizada por Manuel Martínez Arranz (manuelma) con correo m.martineza.2024@alumnos.urjc.es en noviembre de 2025

#include <iostream>
#include <iomanip> // I/O manipulation library
#include "Coleccion.h" // Coleccion class definition

// MÉTODOS SIMPLES ---------------------------------------------------------

// constructor por defecto con tamaño 10, si el array tiene tamaño negativo lanzar una excepción
Coleccion::Coleccion(int arraySize) : size(arraySize), ptr(new int[size]){
  for(size_t i = 0; i < size; ++i){
    ptr[i] = 0; // inicializa los elementos del array a 0
  }
}

// copia del constructor que debe recibir una referencia a otra coleccion
Coleccion::Coleccion(const Coleccion& arrayToCopy) : size(arrayToCopy.size), ptr(new int[size]){
  for (size_t i = 0; i < size; ++i){
    ptr[i] = arrayToCopy.ptr[i]; // copia en el nuevo objeto
  }
}

// destructor
Coleccion::~Coleccion() {
  delete[] ptr; // libera la memoria reserva
}

size_t Coleccion::getSize() const{ // devuelve el tamaño
  return size; // acceso directo, ya que es un atributo
}

// MÉTODOS SOBRECARGA ----------------------------------------------------

// operador de asignación sobrecargado
/*
Coleccion a(5); // this (&a)
Coleccion b(5); // right
a = b; // el método se esta ejecutando SOBRE a
*/
const Coleccion& Coleccion::operator=(const Coleccion& right){ // usaremos "right" ya que así se ha establecido en el .h
  // 1. (Evitamos la autoasignación) ¿Se tratan del mismo objeto? Porque entonces podemos saltarnos todos los pasos, si no entramos en el bucle
  if(&right != this){ // buscamos evitar a = a;
    /*
    ¿Porque es importante esto?:
    Buscaríamos liberar la memoria de 'a' (1) para asignarle los valores de 'a' (2), pero acabaríamos de borrar justo lo que queremos asignar!
    */
    // 2. ¿Tienen el mismo tamaño? Porque entonces podemos saltarnos este paso concreto
    // Debemos borrar el antiguo y crear uno nuevo con el size correspondiente
    if(size != right.size){
      delete[] ptr; // liberación de memoria de this
      size = right.size; // actualizamos (copiamos) el tamaño del objeto actual
      ptr = new int[size]; // guarda el espacio apropiado al tamaño copiado
    }
    // 3. Copia de los elementos de 'right' uno a uno en nuestro atributo 'ptr'
    for (size_t i = 0; i < size; ++i){
      // Explícito: this->ptr[i] = right.ptr[i]; 
      ptr[i] = right.ptr[i]; // copia de los valores
    }
  }
  // 4. Devolvemos el objeto actual por referencia: lo indica la propia función con [[Coleccion&]] Coleccion::operator
  return *this; // devolvemos "a"
  /*
  Esto permite una asignación concatenada:
  Coleccion a, b, c;
  a = b = c; // a = (b = c); --> a = b;
  */
}

// operador de igualdad sobrecargado
bool Coleccion::operator==(const Coleccion& right) const{ // usamos right porque así lo establece el .h
  // 1. Comprobar el tamaño: si son de distinto tamaño no serán iguales nunca
  if(size != right.size){
    return false;
  }
  // 2. Comprobar elemento a elemento
  for(size_t i = 0; i < size; ++i){
    if(ptr[i] != right.ptr[i]){
      return false; // si hay alguna diferencia devolvemos false
    }
  }
  // 3. Si hemos salido del bucle significa que todos sus elementos coinciden, pues devolvemos true  
  return true;
}

/*
// operador de desigualdad sobrecargado: función implementada en el .h
bool operator!=(const Coleccion& right) const{
  return !(*this == right); // invocación del método de igualdad sobrecargado  
}
*/ 

/*
operador de subíndice: ambos tendrán el mismo código, pero servirán para casos distintos
1. Obtiene el valor del elemento en la posición 'num' y permite su modificación (devuelve la referencia propia)
  Ej. coleccion[2] = 5;
2. Obtiene el valor del elemento en la posición 'num', pero no se permite su modificación (devuelve el valor como una copia)
Debemos tener en cuenta dos casos:
a. No aceptar índices ('num') negativos, ya que no existe coleccion[-1]
b. No aceptar índices ('num') mayores o iguales al tamaño, si tenemos un tamaño 10 existirá coleccion[0-9], pero coleccion[10] y en adelante no existirán
*/
int& Coleccion::operator[](int num){
  // size es el atributo tamaño del objeto actual al que tratamos de obtener el elemento en la posición num
  if(num < 0 || static_cast<size_t>(num) >= size){ // pasamos de int a size_t para comparar con el atributo tamaño de la clase
    // cuidado que no tiene sentido hacer num.getSize() porque no pertenece a la clase coleccion, es decir, no es un objeto si no un simple int
    throw; // trate de poner un "return -1", pero como es un int& no me deja hacerlo así que voy a dejar el throw pero sin especificar la excepción, ya que no las hemos dado como tal en esta asignatura aunque tengo conocimiento de ellas por algoritmos
  }
  return ptr[num];
}
int Coleccion::operator[](int num) const{
  if(num < 0 || static_cast<size_t>(num) >= size){
    throw;
  }
  return ptr[num];
}

// operador de salida sobrecargado
std::ostream& operator<<(std::ostream& salida, const Coleccion& coleccion){
  // Recorremos todos los elementos
  for(size_t i = 0; i < coleccion.size; ++i){ // debido a que es una función friend debemos hacer "coleccion.size"
    salida << coleccion.ptr[i] << " "; // imprime elemento a elemento separado de un espacio
  }
  salida << "\n"; // salto de línea al acabar
  return salida; // devuelve la salida
}

// operador de entrada sobrecargado
std::istream& operator>>(std::istream& entrada, Coleccion& coleccion){
  // Recorremos todos los elementos
  for(size_t i = 0; i < coleccion.size; ++i){
    entrada >> coleccion.ptr[i]; // lectura directa en el objeto
  }
  return entrada; // devuelve la entrada
}