#ifndef PROXIMITYSYSTEM_H
#define PROXIMITYSYSTEM_H

class ProximitySystem{
    private:
        

    public:
        ProximitySystem();
        
        void begin(int l_port, int r_port);
        
        // Encoders
        void resetTicks();
        float getLeftTicks();
        float getRightTicks();

        // Movement
        void driveForward(int l, int r);
        void driveBackward(int l, int r);
        void turnLeft(int l, int r);
        void turnRight(int l, int r);

        void stop();

};

#endif