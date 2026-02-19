/**
 * @file CoinVisitor.h
 * @author Mitchell McAuley
 *
 *
 */
 
#pragma once

#include "Visitor.h"
#include "Coin.h"

/**
 * Notifies the coin about certain game events
 */
class CoinVisitor : public Visitor
{
private:
    /// True if visitor behavior corresponds to level 2
    bool mLevel2;
public:
    /**
     * Constructor
     * @param task True if this visitor is for level 2 behavior
     */
    explicit CoinVisitor(bool task) : mLevel2(task) {};
    /**
     * Visit a coin and apply the corresponding action
     * @param coin The coin being visited
     */
    void VisitCoin(Coin* coin) override { mLevel2 ? coin->Level2() : coin->SetValue(coin->GetValue() * 2); }
};