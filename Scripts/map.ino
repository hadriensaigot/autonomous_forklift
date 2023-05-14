const double BOX_WIDTH = 2.0;
const double DRIVEWAY_WIDTH = 7 * BOX_WIDTH;
const int nbBoxes = 10;

struct Vector2D {
    double x;
    double y;
};

void setup() {
    // Your setup code here (if any)
    double step = BOX_WIDTH / 2;

    // Calculate the number of rows
    int numRows = nbBoxes / 2;
    int distanceToBox =  (DRIVEWAY_WIDTH-1)* 2 * step + step

    // Declare the matrix array
    Vector2D map[10][2];

    // Fill the matrix with values
    for (int i = 1 ; i <= numRows; i++) {
        double yPos = (2 * i - 1) * step;
        map[i][0].x = -distanceToBox ;   // x_pos for the first column
        map[i][0].y = yPos;                   // y_pos for the first column

        map[i][1].x = distanceToBox / 2;   // x_pos for the second column
        map[i][1].y = yPos;                  // y_pos for the second column
    }

    // Print the matrix
    for (int i = 0; i < nbBoxes; i++) {
        Serial.print("(");
        Serial.print(map[i][0].x);
        Serial.print(", ");
        Serial.print(map[i][0].y);
        Serial.print(") - (");
        Serial.print(map[i][1].x);
        Serial.print(", ");
        Serial.print(map[i][1].y);
        Serial.println(")");
    }
}

void loop() {
    // Your main code here (if any)
}