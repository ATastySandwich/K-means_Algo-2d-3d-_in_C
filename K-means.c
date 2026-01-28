
// I have methods for a 2d graph on just an x and y
// But i also have a 3d version for an additional z axis

// 3d versions of functions and methods end with "_3d"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Struct declarations
typedef struct {
  int id;
  float dx;
  float dy;
  float lastDx;
  float lastDy;
  bool converged;
} centroid;

typedef struct {
  int id;
  float dx;
  float dy;
  float dz;
  float lastDx;
  float lastDy;
  float lastDz;
  bool converged;
} centroid_3d;

typedef struct {
  int ctrId;
  int dx;
  int dy;
} point;

typedef struct {
  int ctrId;
  int dx;
  int dy;
  int dz;
} point_3d;

// The grid is used a reference for my points, it doesnt actually need to exist
typedef struct {
  int low_x;
  int low_y;
  int high_x;
  int high_y;
} grid;

// Preloads

void assign_point_coords(int len, point points[]);
void assign_centroid_coords(int len, centroid centroids[]);
void assign_centroid_coords_3d(int len, centroid_3d centroids[]);
void assign_centroid_id(int len, centroid centroids[]);
void assign_centroid_id_3d(int len, centroid_3d centroids[]);

// Functions

void assign_point_3d_coords(int num, point_3d points[]) {
  for (int i = 0; i < num; i++) {
    points[i].dx = (rand() % 201 - 100);
    points[i].dy = (rand() % 201 - 100);
    points[i].dz = (rand() % 201 - 100);
  }
}

point_3d *create_points_3d(int num) {
  point_3d *points = malloc(sizeof(point_3d) * num);
  assign_point_3d_coords(num, points);
  return points;
}
centroid_3d *create_centroids_3d(int num) {
  centroid_3d *centroids = malloc(sizeof(centroid_3d) * num);
  assign_centroid_coords_3d(num, centroids);
  assign_centroid_id_3d(num, centroids);
  return centroids;
}
centroid *create_centroids(int num) {
  centroid *centroids = malloc(sizeof(centroid) * num);
  assign_centroid_coords(num, centroids);
  assign_centroid_id(num, centroids);
  return centroids;
}

point *create_points(int num) {
  point *points = malloc(sizeof(point) * num);
  assign_point_coords(num, points);
  return points;
}

void initial_load_3d(point_3d points[], centroid_3d *centroid, int len) {
  for (int i = 0; i < len; i++) {
    points[i].ctrId = centroid->id;
  }
}
void initial_load(point points[], centroid *centroid, int len) {
  for (int i = 0; i < len; i++) {
    points[i].ctrId = centroid->id;
  }
}

void assign_centroid_id_3d(int len, centroid_3d centroids[]) {
  for (int i = 0; i < len; i++) {
    centroids[i].id = i;
    centroids[i].converged = false;
  }
}
void assign_centroid_id(int len, centroid centroids[]) {
  for (int i = 0; i < len; i++) {
    centroids[i].id = i;
    centroids[i].converged = false;
  }
}
void assign_point_coords(int len, point points[]) {

  for (int i = 0; i < 50; i++) {
    // points[i].dx = (rand() % 201 - 100);
    // points[i].dy = (rand() % 201 - 100);
    points[i].dx = 75;
    points[i].dy = 75;
  }
  for (int i = 51; i < 100; i++) {
    // points[i].dx = (rand() % 201 - 100);
    // points[i].dy = (rand() % 201 - 100);
    points[i].dx = -50;
    points[i].dy = 50;
  }
  for (int i = 101; i < 150; i++) {
    // points[i].dx = (rand() % 201 - 100);
    // points[i].dy = (rand() % 201 - 100);
    points[i].dx = 0;
    points[i].dy = -50;
  }
}

void assign_centroid_coords_3d(int len, centroid_3d centroids[]) {
  for (int i = 0; i < len; i++) {
    centroids[i].dx = (rand() % 201 - 100);
    centroids[i].dy = (rand() % 201 - 100);
    centroids[i].dz = (rand() % 201 - 100);
    centroids[i].lastDx = centroids[i].dx;
    centroids[i].lastDy = centroids[i].dy;
    centroids[i].lastDz = centroids[i].dz;
    printf("%f , %f, %f\n", centroids[i].dx, centroids[i].dy, centroids[i].dz);
  }
}

void assign_centroid_coords(int len, centroid centroids[]) {
  for (int i = 0; i < len; i++) {
    centroids[i].dx = (rand() % 201 - 100);
    centroids[i].dy = (rand() % 201 - 100);
    centroids[i].lastDx = centroids[i].dx;
    centroids[i].lastDy = centroids[i].dy;
    printf("%f , %f\n", centroids[i].dx, centroids[i].dy);
  }
}

void assign_ctr_coords_3d(centroid_3d *ctr) {
  ctr->lastDx = ctr->dx;
  ctr->lastDy = ctr->dy;
  ctr->lastDz = ctr->dz;
  ctr->dx = (rand() % 201 - 100);
  ctr->dy = (rand() % 201 - 100);
  ctr->dz = (rand() % 201 - 100);
};

void assign_ctr_coords(centroid *ctr) {
  ctr->lastDx = ctr->dx;
  ctr->lastDy = ctr->dy;
  ctr->dx = (rand() % 201 - 100);
  ctr->dy = (rand() % 201 - 100);
};

void convergance_3d(int cNum, bool *convergence, centroid_3d centroids[]) {
  for (int i = 0; i < cNum; i++) {
    if (round(centroids[i].dx) == round(centroids[i].lastDx) &&
        round(centroids[i].dy) == round(centroids[i].lastDy) &&
        round(centroids[i].dz) == round(centroids[i].lastDz)) {
      centroids[i].converged = true;
    }
  }
}

void convergance(int cNum, bool *convergence, centroid centroids[]) {
  for (int i = 0; i < cNum; i++) {
    if (round(centroids[i].dx) == round(centroids[i].lastDx) &&
        round(centroids[i].dy) == round(centroids[i].lastDy)) {
      centroids[i].converged = true;
    }
  }
}

float length_of_line_3d(centroid_3d ctr, point_3d ptr) {
  float dx = (ctr.dx - ptr.dx);
  float dy = (ctr.dy - ptr.dy);
  float dz = (ctr.dz - ptr.dz);
  return (dx * dx) + (dy * dy) + (dz * dz);
}

float length_of_line(centroid ctr, point ptr) {
  float dx = (ctr.dx - ptr.dx);
  float dy = (ctr.dy - ptr.dy);
  return (dx * dx) + (dy * dy);
}

void sort_points_3d(int ptrLen, int ctrLen, point_3d points[],
                    centroid_3d centroids[]) {
  for (int i = 0; i < ptrLen; i++) {
    for (int j = 0; j < ctrLen; j++) {
      float currentLength =
          (length_of_line_3d(centroids[points[i].ctrId], points[i]));
      float newLength = (length_of_line_3d(centroids[j], points[i]));
      if (newLength < currentLength) {
        points[i].ctrId = centroids[j].id;
      }
    }
  }
}

void sort_points(int ptrLen, int ctrLen, point points[], centroid centroids[]) {
  for (int i = 0; i < ptrLen; i++) {
    for (int j = 0; j < ctrLen; j++) {
      float currentLength =
          (length_of_line(centroids[points[i].ctrId], points[i]));
      float newLength = (length_of_line(centroids[j], points[i]));
      if (newLength < currentLength) {
        points[i].ctrId = centroids[j].id;
      }
    }
  }
}

void reassign_centroid_3d(centroid_3d *centroid, float averageX, float averageY,
                          float averageZ) {
  centroid->lastDx = centroid->dx;
  centroid->lastDy = centroid->dy;
  centroid->lastDz = centroid->dz;
  centroid->dx = averageX;
  centroid->dy = averageY;
  centroid->dz = averageZ;
}

void reassign_centroid(centroid *centroid, float averageX, float averageY) {
  centroid->lastDx = centroid->dx;
  centroid->lastDy = centroid->dy;
  centroid->dx = averageX;
  centroid->dy = averageY;
}

void calculate_average_3d(int ptrLen, int ctrLen, point_3d points[],
                          centroid_3d *centroid) {
  float averageX = 0, averageY = 0, averageZ = 0;
  int len = 0;
  for (int i = 0; i < ptrLen; i++) {
    if (centroid->id == points[i].ctrId) {
      len++;
      averageX += points[i].dx;
      averageY += points[i].dy;
      averageZ += points[i].dz;
    }
  }

  if (len == 0) {
    assign_ctr_coords_3d(centroid);
    return;
  }
  averageX = averageX / len;
  averageY = averageY / len;
  averageZ = averageZ / len;
  reassign_centroid_3d(centroid, averageX, averageY, averageZ);
}

void calculate_average(int ptrLen, int ctrLen, point points[],
                       centroid *centroid) {
  float averageX = 0, averageY = 0;
  int len = 0;
  for (int i = 0; i < ptrLen; i++) {
    if (centroid->id == points[i].ctrId) {
      len++;
      averageX += points[i].dx;
      averageY += points[i].dy;
    }
  }
  if (len == 0) {
    assign_ctr_coords(centroid);
    return;
  }
  averageX = averageX / len;
  averageY = averageY / len;
  reassign_centroid(centroid, averageX, averageY);
}

void get_averages_3d(int ptrLen, int ctrLen, point_3d points[],
                     centroid_3d centroids[]) {
  for (int i = 0; i < ctrLen; i++) {
    calculate_average_3d(ptrLen, ctrLen, points, &centroids[i]);
  }
}

void get_averages(int ptrLen, int ctrLen, point points[],
                  centroid centroids[]) {
  for (int i = 0; i < ctrLen; i++) {
    calculate_average(ptrLen, ctrLen, points, &centroids[i]);
  }
}

void k_mean_3d(int cNum, int pNum, centroid_3d centroids[], point_3d points[]) {

  bool convergence = false;

  int cap = 0;
  int max = 50;
  while (convergence == false && cap < max) {
    cap++;
    sort_points_3d(pNum, cNum, points, centroids);
    get_averages_3d(pNum, cNum, points, centroids);
    for(int i = 0; i < cNum; i ++){
        centroids[i].converged = false;
        }
    convergance_3d(cNum, &convergence, centroids);

    convergence = true;
    for (int i = 0; i < cNum; i++) {
      if (!centroids[i].converged) {
        convergence = false;
        break;
      }  
    }
    printf("Convergence is %b\n", convergence);
  }
  printf("Final coords of centriods\n");
  for (int i = 0; i < cNum; i++) {
    printf("%f , %f , %f\n", centroids[i].dx, centroids[i].dy, centroids[i].dz);
  }
}

void k_mean(int cNum, int pNum, centroid centroids[], point points[]) {
  initial_load(points, &centroids[0], pNum);

  bool convergence = false;
  int cap = 0;
  int max = 50;
  while (convergence == false && cap < max) {
    cap++;
    sort_points(pNum, cNum, points, centroids);
    get_averages(pNum, cNum, points, centroids);
    for(int i = 0; i < cNum; i ++){
        centroids[i].converged = false;
        }
    convergance(cNum, &convergence, centroids);

    convergence = true;
    for (int i = 0; i < cNum; i++) {
      if (!centroids[i].converged) {
        convergence = false;
        break;
      }
    }

    printf("Convergence is %b\n", convergence);
  }
  printf("Final coords of centriods\n");
  for (int i = 0; i < cNum; i++) {
    printf("%f , %f\n", centroids[i].dx, centroids[i].dy);
  }
}

// commented out to export the function, in theory this file would not even have a main()
int main() {
  // Creating the start points
  srand(time(NULL));
//  grid grid = {-100, -100, 100, 100};
//  int cenNum = 8;
//  int pNum = 8000000;
//
//  centroid_3d *centroids_3d = create_centroids_3d(cenNum);
//  point_3d *points_3d = create_points_3d(pNum);
//  centroid *centroids = create_centroids(cenNum);
//  point *points = create_points(pNum);

//  if (centroids == NULL && points == NULL) {
//    printf("Oh no not enough memory, for points/centroids!\n");
//    exit(1);
//  }
//
  k_mean_3d(cenNum, pNum, centroids_3d, points_3d);
//  k_mean(cenNum, pNum, centroids, points);
//  free(centroids_3d);
//  free(centroids);
//  free(points_3d);
//  free(points);
};
