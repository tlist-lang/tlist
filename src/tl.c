#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tlist/tl.h"

typedef int (*node_start_ptr)(int argc, char** argv);

void print_welcome() {
    // ANSI Orange/Gold: \x1b[38;5;208m
    printf("\x1b[38;5;208m");
    printf("___________.__   .__          __    \n");
    printf("\\__    ___/|  | |__| _______/  |_    Welcome to Tlist 0.9\n");
    printf("  |    |   |  | |  |/  ___/\\   __\\           From Zohan Haque/Tlist Team\n");
    printf("  |    |   |  |_|  |\\___ \\  |  |     \n");
    printf("  |____|   |____/__/____  > |__|     tlist-lang.github.io\n");
    printf("                        \\/           \n");
    printf("\x1b[0m\n"); // Reset color
}

int main(int argc, char* argv[]) {
    // 1. Load Node Engine
    HMODULE mod = LoadLibrary("lib\\libnode.dll");
    if (!mod) {
        printf("Please move libnode.dll into the lib folder fellow forker!\n");
        return 1;
    }

    node_start_ptr start = (node_start_ptr)GetProcAddress(mod, "?Start@node@@YAHHQEAPEAD@Z");
    if (!start) start = (node_start_ptr)GetProcAddress(mod, "?Start@node@@YAHHQAPAPAD@Z");
    
    if (!start) {
        printf("error:TL003: Internal Linkage Error\n");
        return 1;
    }

    // 2. File Mode
    if (argc >= 2) {
        FILE* f = fopen(argv[1], "rb");
        if (!f) { printf("error:TL002: Could not open file %s\n", argv[1]); return 1; }
        fseek(f, 0, SEEK_END);
        long sz = ftell(f);
        rewind(f);
        char* src = malloc(sz + 1);
        fread(src, 1, sz, f);
        fclose(f);
        src[sz] = 0;
        
        char* translated = translate_tlist(src);
        char* n_argv[] = { "tl.exe", "--no-warnings", "-e", translated, NULL };
        int res = start(4, n_argv);
        
        free(src);
        free(translated);
        return res;
    }

    // 3. REPL Mode
    print_welcome();

    /* We pass a single long string to Node's -e (eval) flag. 
       This script mimics your translator's logic but stays alive in one process.
    */
    char* repl_bootstrap = 
        "const readline = require('node:readline');"
        "const fs = require('node:fs');"
        "require.extensions['.tl'] = (m, f) => m._compile(fs.readFileSync(f, 'utf8').replace(/extern\\s+/g, 'const ').replace(/outln\\s*\\(/g, 'console.log('), f);"
        "const rl = readline.createInterface({ input: process.stdin, output: process.stdout, prompt: '> ' });"
        "let buffer = '';"
        "rl.prompt();"
        "rl.on('line', (line) => {"
        "  if (line.trim() === 'exit') process.exit(0);"
        "  buffer += line + '\\n';"
        "  if (line.trim().endsWith('{') || line.trim().endsWith('[')) {"
        "    rl.setPrompt('??? ');"
        "    rl.prompt();"
        "    return;"
        "  }"
        "  try {"
        "    let code = buffer.replace(/extern\\s+/g, 'var ').replace(/outln\\s*\\(/g, 'console.log(');"
        "    if (code.trim()) {"
        "       let res = eval(code);"
        "       if (res !== undefined) console.log('\\x1b[90m' + res + '\\x1b[0m');"
        "    }"
        "  } catch(e) {"
        "    let type = e instanceof SyntaxError ? 'TL001' : 'TL002';"
        "    console.error(`error:${type}: ${e.message}`);"
        "  }"
        "  buffer = '';"
        "  rl.setPrompt('> ');"
        "  rl.prompt();"
        "}).on('close', () => process.exit(0));";

    char* n_argv[] = { "tl.exe", "--no-warnings", "-e", repl_bootstrap, NULL };
    
    return start(4, n_argv);
}