#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 50
// 데이터 파일 경로
#define DATA_FILE_PATH "C:\\Users\\stn04\\Downloads\\dataset_id_ascending.csv"
#define MAX_STUDENTS 1000 // 최대 학생 수 임시 설정

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char gender;
    int korean;
    int english;
    int math;
    long long product; // 성적 곱
} Student;

// CSV 파일 로드 함수 정의 (누락 부분)
Student* load_students(const char* filename, int* out_count) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("파일 열기 오류");
        *out_count = 0;
        return NULL;
    }

    // 헤더 행 건너뛰기
    char buffer[256];
    if (fgets(buffer, sizeof(buffer), file) == NULL) {
        fclose(file);
        *out_count = 0;
        return NULL;
    }

    // 메모리 동적 할당
    Student* students = (Student*)malloc(sizeof(Student) * MAX_STUDENTS);
    if (students == NULL) {
        perror("메모리 할당 오류");
        fclose(file);
        *out_count = 0;
        return NULL;
    }

    int count = 0;
    // CSV 구조: id,name,gender,korean,english,math 형식 가정
    while (count < MAX_STUDENTS &&
        fscanf(file, "%d,%[^,],%c,%d,%d,%d",
            &students[count].id,
            students[count].name,
            &students[count].gender,
            &students[count].korean,
            &students[count].english,
            &students[count].math) == 6) {
        count++;
    }

    fclose(file);
    *out_count = count;
    // 실제 데이터 개수에 맞게 메모리 크기 재조정
    Student* final_students = (Student*)realloc(students, sizeof(Student) * count);
    return final_students ? final_students : students;
}

// 순차 탐색
int linear_search(Student* arr, int n, long long key, int* compare) {
    *compare = 0;
    for (int i = 0; i < n; i++) {
        (*compare)++;
        if (arr[i].product == key) return i;
    }
    return -1;
}

// 버블정렬 (비교 횟수 누적)
int sort_students(Student* arr, int n) {
    int count = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            count++;
            if (arr[j].product > arr[j + 1].product) {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return count;
}

// 이진 탐색
int binary_search(Student* arr, int n, long long key, int* compare) {
    int left = 0, right = n - 1;
    *compare = 0;

    while (left <= right) {
        int mid = left + (right - left) / 2; // 안전한 중간값 계산
        (*compare)++;

        if (arr[mid].product == key) return mid;
        else if (arr[mid].product < key) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int main() {
    int count;
    Student* students = load_students(DATA_FILE_PATH, &count);

    if (!students || count == 0) {
        printf("데이터 파일 로드 실패 또는 데이터 없음.\n");
        return 1;
    }

    // 1. 성적 곱(product) 계산 및 저장
    for (int i = 0; i < count; i++)
        students[i].product = (long long)students[i].korean *
        students[i].english *
        students[i].math;

    // 2. 랜덤 키 생성 (0 ~ 1,000,000)
    srand((unsigned)time(NULL));
    long long key = rand() % 1000001;
    printf("--- 과제 수행 결과 ---\n");
    printf("총 학생 수(N): %d\n", count);
    printf("탐색 대상 랜덤 값: %lld\n", key);
    printf("--------------------\n");

    // 2. 순차 탐색 수행 및 비교 횟수 저장
    int comp_linear;
    linear_search(students, count, key, &comp_linear);

    printf("1. 순차 탐색 비교 횟수: %d\n", comp_linear);

    // 3. 정렬 + 이진 탐색 수행 및 비교 횟수 합산

    // 정렬을 위해 데이터 복사
    Student* copy = (Student*)malloc(sizeof(Student) * count);
    if (!copy) {
        perror("메모리 할당 오류");
        free(students);
        return 1;
    }
    memcpy(copy, students, sizeof(Student) * count);

    // 정렬 수행
    int comp_sort = sort_students(copy, count);

    // 이진 탐색 수행
    int comp_binary;
    binary_search(copy, count, key, &comp_binary);

    printf("2. 정렬(버블) + 이진 탐색\n");
    printf("   - 정렬 비교 횟수: %d\n", comp_sort);
    printf("   - 이진 탐색 비교 횟수: %d\n", comp_binary);
    printf("   - 정렬과 탐색의 총 비교 횟수: %d + %d = %d\n",
        comp_sort, comp_binary, comp_sort + comp_binary);
    printf("--------------------\n");

    free(copy);
    free(students);
    return 0;
}