/*
** EPITECH PROJECT, 2026
** ImageWriteException.hpp
** File description:
** declaration of ImageWriteException, an image file that cannot be written
*/

#ifndef IMAGEWRITEEXCEPTION_HPP_
    #define IMAGEWRITEEXCEPTION_HPP_
    #include "Exceptions/FractalException.hpp"

class ImageWriteException : public FractalException {
public:
    using FractalException::FractalException;
};

#endif /* IMAGEWRITEEXCEPTION_HPP_ */
