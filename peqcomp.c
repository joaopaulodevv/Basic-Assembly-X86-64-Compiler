/* João Paulo Soares Lopes 2410876  33A */
#include"peqcomp.h"

struct context{
    int globalIndex;// indice global do array (dentro da struct por organizacao)
    int s1;// cada s representa uma variavel local (nao necessariamente na ordem v1,v2,v3)
    int s2;
    int s3;
    int s4;
    int s5;
}; typedef struct context Context;

int GetOperationIndex(char c){
    switch(c) {
        case 'r': return 1;
        case 'v': return 2;
        case 'i': return 3;
        default: return 0;
    }
}

int SearchVarIndex(int index,Context *context){
    if(context->s1 == index){return 1;}
    else if(context->s2 == index){return 2;}
    else if(context->s3 == index){return 3;}
    else if(context->s4 == index){return 4;}
    else if(context->s5 == index){return 5;}
    
    else{return 0;}
}

void ApplyInitCode(unsigned char* commands){
    unsigned char initcode[4] = {
        0x55,  //pushq   %rbp
        0x48, 0x89, 0xe5  //movq   %rsp,%rbp
    };
    
    for(int i =0; i<4; i++){
        commands[i] = initcode[i];
    } 
}

void ApplyReturnValue(unsigned char* commands,char prefix, int value, Context *context){
    int globalIndex = context->globalIndex;

    if(prefix == '$'){
        commands[globalIndex++] = 0xb8; // movl %eax
        for(int i = 0; i<4; i++){ // aplicando os bytes a serem movidos
            commands[globalIndex] = (unsigned char)value;
            value >>= 8;
            globalIndex++;
        }
    }
    else if(prefix == 'v'){
        char desloc = SearchVarIndex(value,context);
        commands[globalIndex++] = 0x8b; // movl %eax
        commands[globalIndex++] = 0x45;
        commands[globalIndex++] = desloc * -4;
    }

    commands[globalIndex++] = 0xc9; // leave
    commands[globalIndex++] = 0xc3; // ret
    context->globalIndex = globalIndex; // <-- ESSENCIAL

}

void ApplyVarToContext(int pos, int var, Context *context){
    switch(pos){
        case(1):{context->s1 = var;break;}
        case(2):{context->s2 = var;break;}
        case(3):{context->s3 = var;break;}
        case(4):{context->s4 = var;break;}
        case(5):{context->s5 = var;break;}
    }
}

char GetParameterByte(char index){
    switch(index){
        case(1): return 0x7d;
        case(2): return 0x75;
        case(3): return 0x55;
    }
    return 0;
}

void Atr(char prefix,int index,char prefix2,int index2,Context *context, unsigned char* commands){
    unsigned char appendedLines[10];
    appendedLines[0] = 0xc7; // movl
    appendedLines[1] = 0x45; // modo de endereçamento: %rbp + deslocamento

    int ind = SearchVarIndex(index, context); // vê se já existe
    if (ind == 0) {
        ind = SearchVarIndex(0, context);     // procura espaço livre
        ApplyVarToContext(ind, index, context); // aloca no espaco livre (dentre os 5 espacos)
    }
    char desloc = -4 * ind; // deslocamento relativo ao %rbp
    appendedLines[2] = desloc;
    
    if(prefix2 == 'v'){ // atribuindo valor de variavel
        unsigned char varatInstructions[8] = {0x44,0x8b,0x55, // movl -desloc2(%rbp),%r10d 
        0x00,0x44,0x89,0x55,desloc}; // movl %r10d,-desloc(%rbp)
        ind = SearchVarIndex(index2, context);
        char desloc2 = -4 * ind;
        varatInstructions[3] = desloc2; // adiciona o novo deslocamento em relacao a rbp
        for (int i = 0; i < 8; i++) {
            commands[context->globalIndex++] = varatInstructions[i];
        }
    }
    
    else if(prefix2 == '$'){
        // Valor imediato (little endian)
        for (int i = 0; i < 4; i++) {
            appendedLines[3 + i] = (unsigned char)(index2 & 0xFF);
            index2 >>= 8;
        }
        // Copia os 7 bytes pro buffer final
        for (int i = 0; i < 7; i++) {
            commands[context->globalIndex++] = appendedLines[i];
        }
    }

    else if(prefix2 == 'p'){
        commands[context->globalIndex++] = 0x89;
        commands[context->globalIndex++] = GetParameterByte(index2);
        commands[context->globalIndex++] = desloc; // localizacao da variavel a ser atribuida na stack
    }
    
}

unsigned char GetStackSize(Context* context){
    int count = 0;
    if(context->s1 != 0){count++;}
    if(context->s2 != 0){count++;}
    if(context->s3 != 0){count++;}
    if(context->s4 != 0){count++;}
    if(context->s5 != 0){count++;}
    
    if(count< 5){return 0x10;}
    else{return 0x20;}
}

void ApplyOperatorCode(char operator, Context* context, unsigned char* commands) {
    unsigned char* code = NULL;
    int length = 0;

    switch (operator) {
        case '+':
            code = (unsigned char[]){0x45, 0x01, 0xda};
            length = 3;
            break;
        case '-':
            code = (unsigned char[]){0x45, 0x29, 0xda};
            length = 3;
            break;
        case '*':
            code = (unsigned char[]){0x45, 0x0f, 0xaf, 0xd3};
            length = 4;
            break;
    }
    
    for (int i = 0; i < length; i++) {
        commands[context->globalIndex++] = code[i];
    }
}

void Arithmetic(int index,char prefix2,int index2,char operator,char prefix3,int index3,Context* context,unsigned char* commands){
    int ind = SearchVarIndex(index, context); // vê se já existe
    if (ind == 0) {
        ind = SearchVarIndex(0, context);     // procura espaço livre
        ApplyVarToContext(ind, index, context); // aloca no espaco livre (dentre os 5 espacos)
    }
    char desloc = -4 * ind; // deslocamento relativo ao %rbp

    if(prefix2 == '$'){ // item da esquerda for constante
        commands[context->globalIndex++] = 0x41;
        commands[context->globalIndex++] = 0xba; // movl %r10d
        // Copia o valor imediato (little endian)
        for (int i = 0; i < 4; i++) {
            commands[context->globalIndex++] = (unsigned char)(index2 & 0xFF);
            index2 >>= 8;
        }
    }
    else if(prefix2 == 'v'){
        commands[context->globalIndex++] = 0x44; 
        commands[context->globalIndex++] = 0x8b;
        commands[context->globalIndex++] = 0x55; //movl %r10d
        ind = SearchVarIndex(index2, context);
        char desloc2 = -4*ind;
        commands[context->globalIndex++] = desloc2;
    }

    if(prefix3 == '$'){ // item da direita for constante
        commands[context->globalIndex++] = 0x41;
        commands[context->globalIndex++] = 0xbb; // movl %r10d
        // Copia o valor imediato (little endian)
        for (int i = 0; i < 4; i++) {
            commands[context->globalIndex++] = (unsigned char)(index3 & 0xFF);
            index3 >>= 8;
        }
    }
    else if(prefix3 == 'v'){
        commands[context->globalIndex++] = 0x44; 
        commands[context->globalIndex++] = 0x8b;
        commands[context->globalIndex++] = 0x5d; //movl %r10d
        ind = SearchVarIndex(index3, context);
        char desloc3 = -4*ind;
        commands[context->globalIndex++] = desloc3;
    }

    ApplyOperatorCode(operator,context,commands);

    commands[context->globalIndex++] = 0x44;
    commands[context->globalIndex++] = 0x89;
    commands[context->globalIndex++] = 0x55;// movl %r10d
    commands[context->globalIndex++] = desloc;

}

void AtrOrArithmetic(FILE* f,unsigned char* commands,Context *context){
    char operator, prefix;
    int index;
    prefix = 'v';
    fscanf(f, "%d %c",&index, &operator);
    
    if (operator == ':'){ // atribuicao
        char prefix2;
        int index2;
        fscanf(f, " %c%d", &prefix2, &index2);
        Atr(prefix,index,prefix2,index2, context, commands);// funcao de atribuicao
    }

    else if (operator == '='){ // checando para evitar possiveis erros
        char prefix2,prefix3;
        int index2, index3;
        fscanf(f, " %c%d %c %c%d", &prefix2, &index2 , &operator, &prefix3, &index3);
        
        Arithmetic(index,prefix2,index2,operator,prefix3,index3,context,commands);
    }

}

int AllocateLocalVarSpace(unsigned char* commands,Context *context){
    unsigned char initcode[4] = {
        0x48, 0x83, 0xec, 0x00
    };

    for(int i = 0; i<4; i++){
        commands[context->globalIndex] = initcode[i];
        context->globalIndex ++;
    }
    return context->globalIndex-1;
}

void SetByteCountByLineArray(FILE *f, unsigned int* byteCountByLine) {
    for(int i = 0; i < 30; i++){
        byteCountByLine[i] = 0; // <- INICIALIZAÇÃO FUNDAMENTAL
        char tipo;
        int res = fscanf(f, " %c", &tipo); // ignora espaços e lê o primeiro caractere válido
        if (res != 1 || tipo == EOF) break;
        int operation = GetOperationIndex(tipo);

        char prefix, prefix2, prefix3, operator;
        int index, index2, index3;

        if(operation == 1){// return
            fscanf(f, "et %c%d", &prefix, &index);
            if(prefix == '$'){ byteCountByLine[i] = 7;}
            else{ byteCountByLine[i] = 5;}
        }
        else if(operation == 2){// atribuição ou aritmética
            fscanf(f, "%d %c", &index, &operator);
            if (operator == ':'){
                fscanf(f, " %c%d", &prefix2, &index2);
                if(prefix2 == 'v'){ byteCountByLine[i] = 8;}
                else if(prefix2 == '$'){ byteCountByLine[i] = 7;}
                else if(prefix2 == 'p'){ byteCountByLine[i] = 3;}
            }
            else if (operator == '='){
                fscanf(f, " %c%d %c %c%d", &prefix2, &index2 , &operator, &prefix3, &index3);
                if(operator == '*'){byteCountByLine[i] += 4;}
                else{byteCountByLine[i] += 3;}
                if(prefix2 == '$'){byteCountByLine[i] += 6;}
                else if(prefix2 == 'v'){byteCountByLine[i] += 4;}
                if(prefix3 == '$'){byteCountByLine[i] += 6;}
                else if(prefix3 == 'v'){byteCountByLine[i] += 4;}
                byteCountByLine[i] +=4;
            }
        }
        else if(operation == 3){
            fscanf(f, "flez %c%d %d", &prefix, &index,&index2);
            byteCountByLine[i] = 10;
        }
    }
    rewind(f);
}

funcp peqcomp(FILE *f, unsigned char* commands){
    unsigned int byteCountArray[30];
    SetByteCountByLineArray(f,byteCountArray);

    ApplyInitCode(commands);

    Context context = {4,0,0,0,0,0}; // primeiros 4 bytes do inicio do programa

    int pos = AllocateLocalVarSpace(commands,&context);
    char prefix;
    int value, line;
    for(int i = 0; i < 30; i++){ // tamanho maximo de 30 linhas
        char tipo;
        int res = fscanf(f, " %c", &tipo); // ignora espaços e lê o primeiro caractere válido
        if (res != 1 || tipo == EOF) break;
        int operation = GetOperationIndex(tipo);
        if(operation == 0){
            continue;
        }

        else if(operation == 1){//ret
            fscanf(f, "et %c%d", &prefix, &value);
            ApplyReturnValue(commands, prefix, value,&context);
        }

        else if(operation == 2){
            AtrOrArithmetic(f,commands,&context);
        }

        else if(operation == 3){
            fscanf(f, "flez %c%d %d", &prefix, &value, &line);
        
            commands[context.globalIndex++] = 0x83;
            commands[context.globalIndex++] = 0x7d;
            commands[context.globalIndex++] = SearchVarIndex(value, &context) * -4;
            commands[context.globalIndex++] = 0x00;
        
            // jle rel32
            commands[context.globalIndex++] = 0x0f;
            commands[context.globalIndex++] = 0x8e;
        
            // calcular deslocamento absoluto até a linha de destino
            int desloc = 0;
            if(line > i+1){
                for(int j = i+1;j<line-1;j++){
                    
                    desloc += byteCountArray[j];
                }
            }
            else if (line < i+1){
                for(int j = i;j>line-2;j--){
                    
                    desloc -= byteCountArray[j];
                }
            }

            // little endian
            commands[context.globalIndex++] = (unsigned char)(desloc & 0xFF);
            commands[context.globalIndex++] = (unsigned char)((desloc >> 8) & 0xFF);
            commands[context.globalIndex++] = (unsigned char)((desloc >> 16) & 0xFF);
            commands[context.globalIndex++] = (unsigned char)((desloc >> 24) & 0xFF);
        }
        
        
    }
    commands[pos] = GetStackSize(&context); // aloca o valor correto e necessario para a stack

    return (funcp)commands;
}

