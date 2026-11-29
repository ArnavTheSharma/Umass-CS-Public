# Backprop

# Backpropogating is finding the delta value (aka error) of the final output neuron and then attributing the error to each of the input neurons that feed into it

# This will find the decision boundary. Usually 2 features are mapped on an xy plane where one feature is represented by a horizontal line and the other a vertical and since the output neuron is just a weighted sum of these 2 (in most basic example) itll find the line of best fit. If we made the input neuron the feature squared itll generate a diff decision boundary shape, and etc etc
# backprop because you find the
# we find the value of J (error) for every example in training set and can't just run through it again because we need to find new error of same point but with new weights
# batch gradient descent vs stochastic gradient descent
#       adjusting weight after each epoch (when every single data point passed through network from training set) -- bad for large datasets
#       stochastic is updating weights 


# learning rate = alpha
# epochs