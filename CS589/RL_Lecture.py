
# MDP: Markov decisino process


# gamma principle: at every time step you have a gamma. 
#       gamma is between 0 and 1
#       If agent is playing random moves since it doesnt care if it wins right now or in 100 moves so it'll stall. 
#       So to try to make it win as fast as possible we use that equation ()
#       So to maximize reward it needs it needs to minimize this equation \---
#       Not just for winning entire game, can be for capturing queen and stuff too



# S is all possibl states (for chess every baord position, minecraft every world plus your inventory)
# A is every action
# p(s, a, s') is chance that s' happens after s if you take action a
#       Opponent's reply for chess, and for chess the physics response and all
# Reward
#       We want reward now, not in 30 years. There's a formula with gamma times t_0 + gamma^2 times t_2 + ...
#       Can't have infinity reward e.g. if we capture the queen


# Win a chess game after 40 moves, which move deserves the credit
#       credit assignment problem: is reward arrives late, agent must figure out which earlier action caused it
#           If we win 100,000 games we can see which moves are the most common to win

# How agents hand out credit 
#       We could wait for final score after each game, so moves that keep showing up wins collect th emost credit. AKA Monte Carl
#       OR we can play "hot and cold" where a judge 
# decides 




# explore or exploit
#      exploit: d what you already knows works
#      explore: random action
#      epsilon-greedy: like temperature for LLMs. e.g. 0.1



# V(s) = expected return starting



# Q-learning. alpha is learning rate
#      If you got unlucky one time don't let it bias the rest of oyur experiences


# CartPole: Keep a pole hinged on top, it's basically the hello world for deep learning
#       every time step has 2 options: going right or left
#       Agent, environmnet, state (markov), action, reward, episode, policy, value/Q, explore, credit 


# RL you learn from rewards not labeled answers. Goal is total reward over an episode, not the next one, and #

# pip install gymnasium stable-baselines3


# Nov 5, 7-8, Insta cart CTO is coming in