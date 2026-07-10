#include "hamarc/hamarc.h"

int main(int argc, char** argv) {
	hamarc::HammingArchivier archieve(argc, argv);
	archieve.Run();
}
