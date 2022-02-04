// LuaEnv.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <Windows.h>
#include <string>
#include <libloaderapi.h>
#include <thread>
#include <TlHelp32.h>

extern "C"
{
#include "Lua\include\lua.h"
#include "Lua\include\lauxlib.h"
#include "Lua\include\lualib.h"
};



#ifdef _WIN32
#pragma comment(lib,"Lua/liblua54.a")
#endif;

bool CheckLua(lua_State* L, int r) {
    if (r != LUA_OK) {
        std::string error = lua_tostring(L, -1);
        std::cout << error << std::endl;
        return false;
    }
    return true;
}
bool print(std::string str) {
    std::cout << str << std::endl;
    return true;
}
void luaC_checkstring(lua_State* L, int input) {
    if (lua_isstring(L, input)) {
        std::string var = lua_tostring(L, input);
        std::cout << "lua: " << var << std::endl;
    }
}
void luaC_checknumber(lua_State*L,int input) {
    if (lua_isnumber(L, input)) {
        float var = (float)lua_tonumber(L, input);
        std::cout << "lua " << var << std::endl;
    }
}
void luaC_checktable(lua_State*L,int input,std::string SearchTable,std::string Global) {
    if (lua_istable(L, input)) {
        lua_getglobal(L, Global.c_str());
        lua_pushstring(L, SearchTable.c_str());
        lua_gettable(L, input - 1);
        lua_pop(L, 1);
    };
}
void luaC_checkfunction(lua_State* L,std::string Variable, int input, float v1, float v2,int arguments,int returnarguments,std::string message,bool type) {
    lua_getglobal(L, Variable.c_str());
    if (lua_isfunction(L, input)) {
        lua_pushnumber(L, v1);
        lua_pushnumber(L, v2);
        if (CheckLua(L, lua_pcall(L,arguments,returnarguments,0))) { // argument 1 is the LUA STACK, argument 2 is HOW MANY ARGUMENTS WE ARE PROVIDING FOR THIS FUNCTION (2) in this case, argument 3 is HOW MANY ARGUMENTS WE EXPECT IN RETURN FROM THE FUNTION EXAMPLE BEING: function() return "this is 1 argument","this would be 2" end <-- IN THIS EXAMPLE WE WOULD PUT 2 IN THE 3rd PARAMATER, the 3th argument is HOW ERRORS ARE HANDLED
            if (type == false) {
                std::cout << message << " got " << (float)lua_tonumber(L, input) << std::endl;
            }
            else {
                std::cout << message << " got " << lua_tostring(L, input) << std::endl;
            }
        };
    }
}

struct ex { // struct creates structure (public class)
    int shit = 1;
};
const int jjjjj =  1; // const = locks value

static int tester1 = 1; // static = keeps the value until the end of the programs life

std::string ErrorMsg = "Cannot Class Security Check (Identity 1) Requires Identity 21 or [C].\n";
std::string SeriousErrorMsg = "Cannot Class Security Check (Identity -2147483648) Requires Lua Stack Permissions\n";

static int hook(lua_State* L) {
    if (lua_type(L, 3) == LUA_TSTRING) {
        std::string main_check = lua_tostring(L, 3);
        if (main_check != "C") {
            lua_pushstring(L, ErrorMsg.c_str());
            lua_error(L);
        }
    }
    else {
        lua_pushstring(L, ErrorMsg.c_str());
        lua_error(L);
    }
    if (lua_type(L, 1) == LUA_TSTRING) {
        if (lua_isfunction(L,2)) {
            std::string Lwrite = lua_tostring(L, 1);
            lua_CFunction Func = lua_tocfunction(L, 2);
            if (Func != 0 || NULL) {
                if (Lwrite == "Error") {
                    std::cout << ErrorMsg;
                }
                else {
                    lua_getglobal(L, Lwrite.c_str());
                    lua_pushcclosure(L, Func, 0);
                    lua_setglobal(L, Lwrite.c_str());
                }
            }
            else {
                std::cout << "hookfunction failure\n";
            }
        }
        else {
            if (lua_isnil(L, 2)) {
                std::string Lwrite = lua_tostring(L, 1);
                if (Lwrite == "Error") {
                    std::cout << ErrorMsg;
                }
                else {
                    lua_getglobal(L, Lwrite.c_str());
                    lua_pushnil(L);
                    lua_setglobal(L, Lwrite.c_str());
                }
            }
        }
    }
    else 
    {
        if (lua_type(L,1)==LUA_TBOOLEAN) {
            if (lua_tostring(L, 2)) {
                std::string Lwrite = lua_tostring(L, 2);
                lua_getglobal(L, Lwrite.c_str());
                lua_pushnil(L);
                lua_setglobal(L, Lwrite.c_str());
            }
        }
        else {
            if (lua_type(L, 1) == LUA_TTABLE) {
                if (lua_tostring(L, 2)) {
                    std::string Lwrite = lua_tostring(L, 2);
                    if (Lwrite == "_G"||Lwrite == "_ENV") {
                        std::cout << ErrorMsg;
                    }
                    else {
                        lua_getglobal(L, Lwrite.c_str());
                        lua_pushnil(L);
                        lua_setglobal(L, Lwrite.c_str());
                    }
                }
            }
            else {
                if (lua_type(L, 1) == LUA_TSTRING) {
                    if (lua_tostring(L, 2)) {
                        std::string Lwrite = lua_tostring(L, 2);
                        lua_getglobal(L, Lwrite.c_str());
                        lua_pushnil(L);
                        lua_setglobal(L, Lwrite.c_str());
                    }
                }
            }
        }
    }
    return 0;
}
/*
static int GetRunningProcesses(lua_State*L) {
    PROCESSENTRY32 ProcessEntry;
    ProcessEntry.dwSize = sizeof(PROCESSENTRY32);
    auto Processes = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    while (Process32Next(Processes, &ProcessEntry)) {

    };
    return 0;
}
*/
/* function hooks */
std::string hook_string;
int hook_int;
static int LUA_HOOK(lua_State* L) {
    if (lua_type(L, 1) != LUA_TNIL) {
        if (lua_isstring(L, 1)) {
            hook_string = lua_tostring(L, 1);
            lua_pushstring(L, hook_string.c_str());
        }
        else {
            if (lua_isnumber(L, 1)) {
                hook_int = lua_tonumber(L, 1);
                lua_pushnumber(L, hook_int);
            }
        }
    }
    else {
        lua_pushnil(L);
    }
    return 1;
}
/* =============== */
static int clear(lua_State* L) {
    std::system("CLS");
    return 0;
}
static int loadstring(lua_State*L) {
    if (lua_type(L, 1) == LUA_TSTRING) {
        std::string exec = lua_tostring(L, 1);
        if (CheckLua(L, luaL_dostring(L, exec.c_str()))) {

        };
    }
    else {
        lua_pushstring(L, ErrorMsg.c_str());
        lua_error(L);
    }
    return 0;
}
static int Error(lua_State* L) {
    if (lua_type(L, 1) == LUA_TSTRING) {
        lua_error(L);
    }
    else {
        std::cout << "Error requires a string value" << "\n";
        lua_close(L);
    }
    return 0;
}
static int wait(lua_State* L) {
    if (lua_type(L, 1) == LUA_TNUMBER) {
        DWORD Time = lua_tonumber(L, 1);
        Time = Time * 1000;
        Sleep(Time);
    }
    else {
        if (lua_type(L, 1) == LUA_TNIL) {
            Sleep(1);
        }
    }
    return 0;
}
double Ticked = 0;
int StartTick() {
    while (true) {
        Sleep(100);
        Ticked = Ticked + .1;
    }
}
static int tick(lua_State* L) {
    lua_pushnumber(L, Ticked);
    return 1;
}
int main()
{
    std::thread CreateTick(StartTick);

    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    std::cout << "Lua Output: \n\n";

    lua_pushcfunction(L, hook);
    lua_setglobal(L, "hook");

    lua_pushcfunction(L, wait);
    lua_setglobal(L, "wait");

    lua_pushcfunction(L, Error);
    lua_setglobal(L, "Error");

    lua_pushcfunction(L, loadstring);
    lua_setglobal(L, "loadstring");

    lua_pushcfunction(L, clear);
    lua_setglobal(L, "ClearConsole");

    lua_pushcfunction(L, LUA_HOOK);
    lua_setglobal(L, "LUA_HOOK");

    lua_pushcfunction(L, tick);
    lua_setglobal(L, "tick");

    if (CheckLua(L, luaL_dofile(L, "LuaPreDefined.lua"))) {

    }
    if (CheckLua(L, luaL_dofile(L, "LuaExec.lua"))) {
        lua_pushcfunction(L, Error);
        lua_setglobal(L, "CError");
        if (CheckLua(L, luaL_dostring(L, "if(typeof(_G)~=[[table]])then CError([[\nCannot Class Security Check (Identity 1) Requires Identity 20.]]) elseif(getmetatable(_G)~=[[_G Enviornment Protection]])then CError([[\nCannot Class Security Check (Identity 1) Requires Identity 20.]]) end"))) {

        }
    }
    std::system("pause");
    lua_close(L);
    CreateTick.detach();
    return 0;
}