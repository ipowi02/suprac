#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <optional>
#include <cassert>
#include <map>

#define FIN "example.sc"

#define UTILS_IMPL
#include "utils.hpp"


// The following are to cache the keywords, so we do not have to compare/allocate as much (i hope)
enum {
     DATATYPE, MATCH, OTHERWISE
};
static std::string keywords[] = {
     "datatype", "match", "otherwise"
};

std::map<int, std::string> datatypes{};

bool isid(unsigned char c) {
     return isalnum(c) || c == '_';
}
bool isid_start(unsigned char c) {
     return isalpha(c) || c == '_';
}

bool isid(const std::string& s) {
     if (!isid_start(s[0])) return false;
     for (const char *p = s.c_str() + 1; *p; p++) {
	  if (!isid(*p)) return false;
     }
     return true;
}

int main(int argc, char** argv) {
     const std::string src = slurp_file(FIN);
     assert(!src.empty());
     
     auto parser = Source(src);

     bool parsing_datatype = false;
     bool parsing_match = false;
     
     while (parser) {
	  char c = parser.peek();

	  if (parsing_datatype) {
	       parser.skip_ws();
	       std::string token = parser.read_word();
	       if (token.empty()) parser.crashf("Directive `{}` not followed by an identifier.", keywords[DATATYPE]);
	       if (!isid(token)) parser.crashf("Token `{}` is not a valid identifier", token);

	       
	       
	  }
	  if (parsing_match) {
	       
	  }
	  
	  switch (c) {
	  case '\f':
	  case '\n':
	  case '\r':
	  case '\t':
	  case ' ':
	  case '\v': {
	       parser.skip_ws();
	       continue;
	  }
	       
	  case '@': {
	       if (parser.match(keywords[DATATYPE])) {
		    parsing_datatype = true;
		    continue;
	       } else if (parser.match(keywords[MATCH])) {
		    parsing_match = true;
		    continue;
	       } else {
		    parser.crash("Unknown directive after '@");
	       }
	  }
	       
	  }

     }
     
}

/* Rewrite:
   @datatype Foo {
       Bar(int);
       Baz(char*, float);
       Bruh;
   };
   to:
   typedef enum {
       Bar_Tag,
       Baz_Tag,
       Foo_Kind_Count,
   } Foo_Kind;

   typedef struct {
       Foo_Kind kind;
       union {
           int Bar;
	   struct {
	       char* _0;
	       float _1;
	   } Baz;
	   // Bruh does not create a union member.
       };
   } Foo;

   and:
   @match (foo) {
       Bar(x) {
          ...
       };
       Baz(x, y) {
        ...
       };
       otherwise {
          ...
       };
   }
   to:
   switch (foo.kind) {
      case Bar: {
         int *x = &foo.Bar;
	 ...
	 break;
      }
      case Baz: {
         char **x = &foo.Baz._0;
	 float *y = &foo.Baz._1;
	 ...
      } break;
      default: {
         ...
      }
   }
   
   
 */
