/**
 * @file LevelLoaderTest.cpp
 * @author Joe Vondrak
 */
#include <pch.h>
#include "gtest/gtest.h"
#include <Level.h>
#include <Game.h>
#include <Platform.h>
#include <Coin.h>

//path for level one file
static const wxString kLevel1 = L"resources/levels/level1.xml";

/**
 * mock visitor classes
 */
class PositionVisitor : public Visitor
{
public:
    /// position of goalpost
    wxPoint mGoalPos = wxPoint(-1,-1);
    ///positions of platforms
    std::vector<wxPoint> mPlatPos;
    /// position of first five coins
    std::vector<wxPoint> mCoinPos;

    /**
     * visit goal
     * @param goal g
     */
    void VisitGoalpost(GoalPost* goal) override
    { mGoalPos = wxPoint(goal->GetX(), goal->GetY()); }

    /**
     * platform
     * @param plat p
     */
    void VisitPlatform(Platform* plat) override
    { mPlatPos.push_back(wxPoint(plat->GetX(), plat->GetY())); }

    /**
     * coin
     * @param coin c
     */
    void VisitCoin(Coin* coin) override
    { mCoinPos.push_back(wxPoint( coin->GetX(), coin->GetY() )); }
};

/**
 * Tests the position of the items
 */
TEST(LevelLoader, AllPositions)
{
    Game game;
    game.Load(1);

// The first five platforms in the xml file
    wxPoint fromXml[5] = {wxPoint(768, 944),
        wxPoint(848, 688),
        wxPoint(1120, 432),
        wxPoint(1456, 528),
        wxPoint(2080, 944)};

    /// The first five coins in the xml
    wxPoint fromXml2[5] = {wxPoint(1024, 112),
        wxPoint(1120, 112),
        wxPoint(1216, 112),
        wxPoint(1440, 112),
        wxPoint(1440, 48)};

    PositionVisitor visitor;
    game.Accept(&visitor);

    ASSERT_EQ(visitor.mGoalPos, wxPoint(6912, 828));

    for (int i = 0; i < 5; i++)
    {
        ASSERT_EQ(visitor.mPlatPos[i], fromXml[i]);
        ASSERT_EQ(visitor.mCoinPos[i], fromXml2[i]);
    }
}