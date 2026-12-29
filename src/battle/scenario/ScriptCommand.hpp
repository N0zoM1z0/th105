#pragma once

#include <stddef.h>
#include <string>

// A polymorphic command base and the TCommandN specializations. A factory
// stores its registry ID at +0x04; the parsed payload starts at +0x08.
class CCommandBase {
public:
    virtual ~CCommandBase() {}
    virtual void parse(char *string) = 0;

    int command_id;
};

class CCommand0 : public CCommandBase {
public:
    virtual void parse(char *string);
};

template <class A> class TCommand1 : public CCommandBase {
public:
    A arg0;
    virtual void parse(char *string);
};

template <class A, class B> class TCommand2 : public CCommandBase {
public:
    A arg0;
    B arg1;
    virtual void parse(char *string);
};

template <class A, class B, class C> class TCommand3 : public CCommandBase {
public:
    A arg0;
    B arg1;
    C arg2;
    virtual void parse(char *string);
};

template <class A, class B, class C, class D> class TCommand4 : public CCommandBase {
public:
    A arg0;
    B arg1;
    C arg2;
    D arg3;
    virtual void parse(char *string);
};

template <class A, class B, class C, class D, class E> class TCommand5 : public CCommandBase {
public:
    A arg0;
    B arg1;
    C arg2;
    D arg3;
    E arg4;
    virtual void parse(char *string);
};

class CComCharacter : public CCommandBase {
public:
    virtual void parse(char *string);

    std::string directory;
    int x;
    int y;
    unsigned char slot;
    unsigned char color[3];
};

typedef char CCommandBaseLayout[sizeof(CCommandBase) == 8 && offsetof(CCommandBase, command_id) == 4
                                    ? 1
                                    : -1];
typedef char CComCharacter_size_must_be_0x30[sizeof(CComCharacter) == 0x30 ? 1 : -1];
