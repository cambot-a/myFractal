/*
** EPITECH PROJECT, 2026
** JobCallback.hpp
** File description:
** declaration of JobCallback, the type of a job run by the thread pool
*/

#ifndef JOBCALLBACK_HPP_
    #define JOBCALLBACK_HPP_
    #include <functional>

using JobCallback = std::function<void()>;

#endif /* JOBCALLBACK_HPP_ */
