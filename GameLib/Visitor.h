/**
 * @file Visitor.h
 * @author Mitchell McAuley
 *
 * Deifinition of class Visitor
 */
 
#ifndef VISITOR_H
#define VISITOR_H


class ItemBackground;
class FootBall;
class Platform;
class Coin;
class Sparty;
class GoalPost;
class Enemy;
class Bowser;


/**
 * Visits items contained in the game
 */
class Visitor {
protected:
    /**
     * Constructor
     * Ensures this is an abstract class
     */
    Visitor() {}
private:

public:
    virtual ~Visitor() {}

    /**
     * visit the background
     * @param background the background we are visiting
     */
    virtual void VisitBackground(ItemBackground * background) {}

    /**
     * visit the football
     * @param football The football object
     */
    virtual void VisitFootball(FootBall * football) {}
    /**
      * visit the platform
      * @param platform The platform object
      */
    virtual void VisitPlatform(Platform * platform) {}
    /**
     * visit the coin
     * @param coin The coin object
     */
    virtual void VisitCoin(Coin * coin) {}
    /**
     * visit the Sparty
     * @param sparty The sparty object
     */
    virtual void VisitSparty(Sparty* sparty) {}
    /**
     * visit the Bowser
     * @param bowser The Bowser object
     */
    virtual void VisitBowser(Bowser* bowser) {}
    /**
     * visit the Enemy
     * @param uom The Enemy object
     */
    virtual void VisitEnemy(Enemy * uom) {}

    /**
     * visit the goalpost
     * @param goal The goalpost object
     */
    virtual void VisitGoalpost(GoalPost* goal) {}
};



#endif //VISITOR_H
