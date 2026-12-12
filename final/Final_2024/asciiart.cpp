#include <fstream>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <vector>

using namespace std;

const string CHARSET = "_`.^'|~,/-:;)({}?[]*+1iljc&vtruoIJwzCnLxZkhfUaOX8%bmd#qpW@";
const int charset_size = CHARSET.size();

/**
 * Representa un único píxel con componentes rojo, verde y azul.
 */
struct Pixel {
    unsigned char r, g, b;

    /**
     * @brief Calcula el valor LUMA8 del píxel.
     *
     * El valor LUMA8 representa el brillo percibido del color del píxel en el espacio de color sRGB.
     * Se calcula usando la fórmula ponderada:
     * LUMA8 = 0.2126 * R + 0.7152 * G + 0.0722 * B
     *
     * @return unsigned char El brillo percibido del píxel, entre 0 (negro) y 255 (blanco).
     */
    unsigned char get_luma8() const{
	unsigned char LUMA8 = 0.2126 * r + 0.7152 * g + 0.0722 * b;
	return LUMA8;
    }
};

/**
 * Representa una imagen como una matriz de píxeles.
 */
class Image {
  private:
    size_t width, height;        ///< Dimensiones de la imagen.
    vector<vector<Pixel>> data;  ///< Matriz 2D de píxeles.

  public:
    /**
     * @brief Constructor por defecto.
     */
    Image() : width(0), height(0) {}

    /**
     * @brief Método para cargar una imagen en formato P6 PPM desde un archivo.
     *
     * Este método lee un archivo PPM (formato P6) y carga los datos de los píxeles
     * en la estructura de la imagen.
     *
     * @param filename El nombre del archivo a cargar.
     * @throw runtime_error Si ocurre algún problema al leer el archivo.
     */
    void load_from_p6(const string &filename) {
        ifstream file(filename, ios::binary);
        if (!file) {
            throw runtime_error("Error al abrir el archivo: " + filename);
        }

        // Leer y validar la cabecera del archivo PPM
        string format;
        file >> format;
        if (format != "P6") {
            throw runtime_error("Formato no soportado: " + format);
        }

        file >> width >> height;

        int maxColorValue;
        file >> maxColorValue;

        if (maxColorValue != 255) {
            throw runtime_error("Valor máximo de color no soportado: " +
                                to_string(maxColorValue));
        }

        // Consumir el salto de línea final después de la cabecera
        file.ignore(1);

        // Reservar memoria para la imagen
        data.resize(height, vector<Pixel>(width));

        // Leer los datos de los píxeles
        for (size_t y = 0; y < height; ++y) {
            file.read(reinterpret_cast<char *>(data[y].data()),
                      width * sizeof(Pixel));
        }

        if (!file) {
            throw runtime_error("Error al leer los datos de píxeles del archivo.");
        }

        file.close();
    }

    /**
     * @brief Obtiene las dimensiones de la imagen.
     *
     * @return std::pair<size_t, size_t> Un par que contiene la altura y el ancho de la imagen.
     */
    pair<size_t, size_t> shape() const{
	    pair<size_t, size_t> par = {height, width};
	    return par;
    }

    /**
     * @brief Accede a un píxel en las coordenadas dadas.
     *
     * @param x Coordenada horizontal (columna).
     * @param y Coordenada vertical (fila).
     * @return Una referencia constante al píxel solicitado.
     */
    const Pixel &operator()(size_t x, size_t y) const{
	    return data[y][x];
    }

    /**
     * @brief Accede a un píxel en las coordenadas dadas.
     *
     * @param x Coordenada horizontal (columna).
     * @param y Coordenada vertical (fila).
     * @return Una referencia al píxel solicitado.
     */
    Pixel &operator()(int x, int y){
	    return data[y][x];
    }
};

/**
 * Representa una imagen en arte ASCII.
 */
class AsciiArtImage {
    size_t width, height;  ///< Dimensiones de la imagen ASCII.
    vector<string> data;   ///< Datos de arte ASCII. cada string describe una linea

  public:
    /**
     * @brief Constructor por defecto.
     */
    AsciiArtImage() : width(0), height(0) {}

    /**
     * @brief Convierte una imagen en una representación de arte ASCII.
     *
     * Este método toma una imagen representada como una matriz de píxeles
     * y convierte cada píxel en un carácter del conjunto de caracteres (CHARSET)
     * basado en su brillo percibido (LUMA8). Los píxeles más oscuros se asignan a
     * caracteres al inicio de CHARSET y los más brillantes al final.
     *
     * @param img La imagen que se convertirá en arte ASCII.
     */
    void from_image(const Image &img){

	    //height veces, hago un string de width ancho mas \n.
	    //Cada caracter del string es evaluar el pixel con el LUMA

	    pair<size_t, size_t> par = img.shape();

	    height = par.first; width = par.second;
	    for(int i = 0; i < height; i++){

		    string aux;
		    for(int j = 0; j < width; j++){
			    unsigned char luma = img(j,i).get_luma8();
			    size_t index = (size_t)(luma / 255.0 * (charset_size - 1));
			    char c = CHARSET[index];
			    aux.push_back(c);
		    }
		    aux.push_back('\n');
		    data.push_back(aux);
	    }
    }


    /**
     * @brief Sobrecarga del operador de salida para imprimir arte ASCII.
     *
     * @param os Flujo de salida.
     * @param img Imagen ASCII a imprimir.
     * @return Flujo de salida actualizado.
     */
    friend ostream &operator<<(ostream &os, const AsciiArtImage &img);

    /**
     * brief Imprime la imagen a un archivo html.
     *
     * @param filaname Nombre del archivo de salida.
     * @throw runtime_error Si ocurre algún problema al leer el archivo.
     */
    void print_to_html(const string &filename) {
        ofstream f_html(filename);
        if (!f_html) {
            throw runtime_error("Error al abrir el archivo: " + filename);
        }

        f_html << "<html>\n"
               << "<head>\n"
               << "<style>\n"
               << "body {\n"
               << "    background-color: black;\n"
               << "    color: white;\n"
               << "    line-height: 1ch;\n"
               << "}\n"
               << "</style>\n"
               << "</head>\n"
               << "<body>\n"
               << "<pre>\n"
               << "<code>\n"
               << *this
               << "</code>\n"
               << "</pre>\n"
               << "</body>\n"
               << "</html>";
    }

    /**
     * brief Imprime la imagen a un archivo de texto.
     *
     * @param filaname Nombre del archivo de salida.
     * @throw runtime_error Si ocurre algún problema al leer el archivo.
     */
    void print_to_txt(const string &filename){ 
		ofstream archivo(filename);

		if(!archivo)
			throw runtime_error("Error al abrir txt");

		for(string s : data)
			archivo << s;
		return;
    }


};

ostream &operator<<(ostream &os, const AsciiArtImage &img){
		for(string s : img.data)
			os << s;
		return os;
}


int main() {
    try {
        Image img;
        img.load_from_p6("einstein.ppm");
        AsciiArtImage ascii_art;
        ascii_art.from_image(img);

        cout << ascii_art;

        ascii_art.print_to_txt("einstein.txt");
        ascii_art.print_to_html("einstein.html");

    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << '\n';
    }

    return 0;
}
