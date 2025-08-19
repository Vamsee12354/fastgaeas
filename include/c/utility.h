#ifndef FASTGRAPH_UTILITY_H
#define FASTGRAPH_UTILITY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int* read_graph(const char* file_name) {
    FILE* input_file = fopen(file_name, "r");
    char* line = NULL;
    size_t len = 0;

    if(!input_file) {
        exit(1);
    }

    getline(&line, &len, input_file);
    
    int n, m;
    sscanf(line, "%d %d", &n, &m);

    int* graph = malloc(sizeof(int) * (2 * m + 2));
    graph[0] = n;
    graph[1] = m;

    int u, v;
    for(int i = 0; i < m; ++i) {
        getline(&line, &len, input_file);
        sscanf(line, "%d, %d", &u, &v);
        graph[2*i + 2] = u;
        graph[2*i + 1 + 2] = v;
    }
    
    free(line);
    fclose(input_file);

    return graph;
}

// linked lists allow us to avoid doing two passes over the input
typedef struct EdgeEntry {
    int u, v;
    struct EdgeEntry* next;
} EdgeEntry;

typedef struct GraphData {
    int n;
    int m;
    EdgeEntry* head;
    EdgeEntry* tail;
} GraphData;

// typedef struct GmlGraph {
//     int n;
//     int m;
//     IntPair* edge_list;
// } GmlGraph;

void insert_entry(GraphData* list) {
    EdgeEntry* new_e = malloc(sizeof(EdgeEntry));
    if(list->head == NULL) {
        list->head = list->tail = new_e;
    } else {
        list->tail->next = new_e;
        list->tail = new_e;
        list->m++;
    }
}

void free_graphdata(GraphData* data) {
    EdgeEntry* current = data->head;
    while(current != NULL) {
        EdgeEntry* next = current->next;
        free(current);
        current = next;
    }
    data->head = NULL;
    data->tail = NULL;
}

int* read_gml(const char* file_name) {
    int* gml_data = NULL;

    FILE* input_file = fopen(file_name, "r");
    char* line = malloc(sizeof(char) * 1024);
    size_t len = 1024;

    if(!input_file) {
        exit(1);
    }

    ssize_t read = getline(&line, &len, input_file);

    GraphData data = { 0, 0, NULL, NULL };
    while(read != -1) {
        if(strstr(line, "node [")) {
            data.n++;
        } else if (strstr(line, "edge [")) {
            insert_entry(&data);
            while(!strstr(line, "]")) {
                read = getline(&line, &len, input_file);
                char* source = strstr(line, "source ");
                char* target = strstr(line, "target ");
                if(source) {
                    data.tail->u = strtol(source + /*strlen("source ")*/ 7, NULL, 10);
                } else if(target) {
                    data.tail->v = strtol(target + /*strlen("target ")*/ 7, NULL, 10);
                }
            }
        }
        read = getline(&line, &len, input_file);
    }

    free(line);
    fclose(input_file);

    gml_data = malloc(sizeof(int) * (2 * data.m + 2));
    gml_data[0] = data.n;
    gml_data[1] = data.m;
    EdgeEntry* current = data.head;
    for(int i = 0; i < data.m; i++) {
        gml_data[2*i + 2] = current->u;
        gml_data[2*i + 1 + 2] = current->v;
        current = current->next; 
    }

    free_graphdata(&data);

    return gml_data;
}

void print_nums(int* nums) {
    if(nums[0] == 0) {
        printf("[]\n");
    } else {
        printf("[");
        for(int i = 0; i < nums[0] - 1; ++i) {
            printf("%d, ", nums[i+1]);
        }
        printf("%d]\n", nums[nums[0]]);
    }
}

void print_arr(unsigned int* arr, int n) {
    if(n == 0) {
        printf("[]\n");
    } else {
        printf("[");
        for(int i = 0; i < n-1; ++i) {
            printf("%d, ", arr[i]);
        }
        printf("%d]\n", arr[n-1]);
    }
}

#endif