#ifndef EXCEPTION_HPP
    #define EXCEPTION_HPP

    #include <exception>
    #include <string>

/**
 * @brief Exception personnalisée pour les erreurs de parsing
 */
class Ray_Exception : public std::exception {
private:
    std::string message;
    std::string filename;
    std::string section;
    int line;

public:
    /**
     * @brief Constructeur simple avec message
     * @param msg Message d'erreur
     */
    explicit Ray_Exception(const std::string& msg) 
        : message(msg), filename(""), section(""), line(-1) {}

    /**
     * @brief Constructeur avec fichier
     * @param msg Message d'erreur
     * @param file Nom du fichier
     */
    Ray_Exception(const std::string& msg, const std::string& file) 
        : message(msg), filename(file), section(""), line(-1) {}

    /**
     * @brief Constructeur avec fichier et section
     * @param msg Message d'erreur
     * @param file Nom du fichier
     * @param sect Section du fichier
     */
    Ray_Exception(const std::string& msg, const std::string& file, const std::string& sect) 
        : message(msg), filename(file), section(sect), line(-1) {}

    /**
     * @brief Constructeur complet
     * @param msg Message d'erreur
     * @param file Nom du fichier
     * @param sect Section du fichier
     * @param lineNum Numéro de ligne
     */
    Ray_Exception(const std::string& msg, const std::string& file, const std::string& sect, int lineNum) 
        : message(msg), filename(file), section(sect), line(lineNum) {}

    /**
     * @brief Retourne le message d'erreur formaté
     */
    const char* what() const noexcept override
    {
        static std::string fullMessage;
        fullMessage = "Parsing Error";
        
        if (!filename.empty()) {
            fullMessage += " in file '" + filename + "'";
        }
        if (!section.empty()) {
            fullMessage += " in section '" + section + "'";
        }
        if (line > 0) {
            fullMessage += " at line " + std::to_string(line);
        }
        fullMessage += ": " + message;
        return fullMessage.c_str();
    }

    /**
     * @brief Getters pour accéder aux détails
     */
    const std::string& getMessage() const { return message; }
    const std::string& getFilename() const { return filename; }
    const std::string& getSection() const { return section; }
    int getLine() const { return line; }
};

#endif