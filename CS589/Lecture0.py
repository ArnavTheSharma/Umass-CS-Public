# supervised learning = feeding a dataset containing laeleed training exampes (goal is to create a predictive model)
#       linear regression


# unsupervised learning = unlabeled data (no correct/expected answer given to AI) -- can make clusters/groupings to find trends (e.g. luxury car buyers prioritize speedperformance vs economy/comfort)
#       descriptive model to find intereseting patterns


# Reinforcement learning = there's someone evaluating your actions but not telling you WHICH actions is correct -- reward function
#       agent taking action in an environment. Feed back state and reward
#       reward function - positive or negative number
#       e.g. moving robot we don't care about the specific torques it applies to walk and all but we watch it perform and score it (ok u went to this location score out of 10)
#       we don't have a laplaces demon to tell every little correct thing
#       training a robot to run as fast as possible w/o fallingin a simulated environment (it moves in  bizzare way since no reward function for conserving energy/running efficiently e.g. "punching air for momentum hard")



# Neural Network
#       friends, funny score, topic popularity is all the input layer nodes. 
#       need to be smart with order you train data (cant train on 500 cats first then 500 dogs it'll "forget" the cat weights)
#       predicting handwritten numbers -- they made binary matrix of 1's and 0's (black ink or not) so 16x16 = 256 input nodes and you propogate through hidden layers -- see 3b1b video


# ML neural networks is a black box + hard to trian morals in say autonomous cars
# they do discriminate sometimes, esp by race, if we train them
