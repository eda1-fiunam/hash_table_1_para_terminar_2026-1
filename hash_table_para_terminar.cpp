// Versión para tipos simples. Implementa un Set (Conjunto)

#include <array>
#include <string>
#include <optional>
#include <iostream>

enum eSlotStatus{ FREE, OCCUPIED, DELETED };

struct EntryTable
{
   // aunque es un int (con signo), la LLAVE siempre debe ser entera positiva. 
   // Además, para este ejemplo, la llave también es el valor:
   int key;

   // indica el estado de la celda:
   eSlotStatus status{FREE};
};

template<unsigned SIZE>
class HashTable
{
   private:
      // el contenedor es un arreglo estático porque esta versión no
      // cambia el tamaño de la tabla hash (no hace rehashing):
      std::array<EntryTable,SIZE> m_table;

      // es el número actual de elementos en la tabla:
      size_t m_len{0};

      int hash_fn( int key )
      {
         return key % m_table.size();
      }
   
      // esta función privada la vamos a necesitar tanto para la búsqueda como para la
      // eliminación de elementos:
      std::optional<int> contains( int key )
      {
         // terminar
      }

   public:
      HashTable() = default;

      size_t len()
      {
         return m_len;
      }

      bool is_full()
      {
         return m_len == m_table.size();
      }

      // sólo para depuración (las funciones no imprimen):
      void print_structure( int v )
      {
         std::cerr << v << ": ";
         int i = 0;
         for( auto& entry : m_table )
         {
            std::cerr << "{[" << i << "](";
            if( entry.status == FREE ) std::cerr << "FREE";
            else if( entry.status == OCCUPIED ) std::cerr << "Key=" << entry.key;
            else if( entry.status == DELETED ) std::cerr << "DEL";
            else std::cerr << "EROOR";

            std::cerr << ")}, ";

            ++i;
         }
         std::cerr << "\n\n";
      }

      bool insert( int key )
      {
         // terminar
      }

      // debido a la dualidad llave=valor, sólo prueba la existencia (está/no está, true/false):
      bool search( int key )
      {
         auto ret_val = contains( key );

         // forma corta:
         // return ret_val.has_value();

         // forma larga:
         if( ret_val.has_value() == true )
         {
            return true;
         }
         else
         {
            return false;
         }
      }

      // no podemos usar la palabra delete porque es una palabra reservada de C++
      bool erase( int key )
      {
         // terminar
      }
};

int main()
{
   HashTable<10> ht;

   ht.insert( 17 );
   ht.insert( 23 );
   ht.insert( 88 );
   ht.insert( 67 );
   ht.insert( 49 );
   ht.print_structure( 1 );


   std::cout << "Searching for 23: " << (ht.search( 23 ) == true ? "FOUND" : "NOT FOUND") << "\n";
   std::cout << "Searching for 67: " << (ht.search( 67 ) == true ? "FOUND" : "NOT FOUND") << "\n";
   std::cout << "Searching for 98: " << (ht.search( 98 ) == true ? "FOUND" : "NOT FOUND") << "\n";


   bool erased = ht.erase( 17 );
   std::cout << "Erasing for 17: " << (erased == true ? "ERASED" : "NOT IN TABLE") << "\n";
   ht.print_structure( 2 );

   std::cout << "Erasing for 17: " << (ht.erase( 17 ) ? "ERASED" : "NOT IN TABLE") << "\n";

   // una vez borrado el 17 veamos que pasa con el 67:
   std::cout << "Searching for 67: " << (ht.search( 67 ) == true ? "FOUND" : "NOT FOUND") << "\n";
   

   // debería ser insertado en el índice 7:
   std::cout << "Inserting for 27: " << (ht.insert( 27 ) == true ? "INSERTED" : "DUPLICATED") << "\n";
   ht.print_structure(3);

   std::cout << "Searching for 27: " << (ht.search( 27 ) == true ? "FOUND" : "NOT FOUND") << "\n";


   std::cout << "Erasing for 67: " << (ht.erase( 67 ) ? "ERASED" : "NOT IN TABLE") << "\n";
   ht.print_structure(4);

   std::cout << "Inserting for 49: " << (ht.insert( 49 ) == true ? "INSERTED" : "DUPLICATED") << "\n";
   ht.print_structure(5);

   std::cout << "Inserting for 19: " << (ht.insert( 19 ) == true ? "INSERTED" : "DUPLICATED") << "\n";
   ht.print_structure(6);
}
