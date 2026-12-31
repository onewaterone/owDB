#pragma once
#include <exception>
//
// Created by Admin on 2026/12/26.
//
//const std::string NotFoundDatabaseError="Not Found Database!";
struct Pause : public std::exception {
    const char * what () const throw () override {return "Thread stop...";}
};
struct NotFoundDatabase : public std::exception {
    const char * what () const throw () override {return "Not found this database!!!";}
};
struct ExisitDatabase : public std::exception {
    const char * what () const throw () override {return "Exisit database!!!";}
};
struct WriteLock : public std::exception {
    const char * what () const throw () override {return "Write is locking!";}
};
struct NotFoundIndex : public std::exception {
    const char * what () const throw () override {return "Not found this index!!!";}
};
struct IllegalData : public std::exception {
    const char * what () const throw () override {return "Illegal data!";}
};
struct UnknowError : public std::exception {
    const char * what () const throw () override {return "UnknowError!";}
};
struct CreateIOError : public std::exception {
    const char * what () const throw () override {return "Could create new file!";}
};