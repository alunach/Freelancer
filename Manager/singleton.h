#ifndef SINGLETON_H
#define SINGLETON_H

#include "managerglobal.h"

template <class T>
class MANAGERSHARED_EXPORT Singleton
{
public:
    static T* md_p_instance;

    explicit Singleton(){ }
    virtual ~Singleton(){ }
    //singleton(singleton const &);
    //singleton &operator=(singleton const &);
public:
    static void destroy_instance()
    {
        if(md_p_instance != 0) {
            //delete md_p_instance;
            //md_p_instance= 0;
        }
    }

    static T* get_instance()
    {
        if(md_p_instance == 0)
        {
            md_p_instance = new T();
        }

        return md_p_instance;
    }
};
template<class T>
T* Singleton<T>::md_p_instance = 0;

#define SINGLETON(T) Singleton< T >::get_instance()
#define SINGLETON_DESTROY(T) Singleton< T >::destroy_instance()

#endif // SINGLETON_H
