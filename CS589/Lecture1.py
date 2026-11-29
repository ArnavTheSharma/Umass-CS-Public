# KNN - supervisd ML (data points with labels). K is a hyperparameter.
# small K will have low bias highh variance (overfit) but large K underfits
# If k=n then it always predicts majority class

# euclidean distance, manhattan, cosine 

# test set vs train set (90 10). 
# train val test. Val typically smaller than test
#       60 20 20 (val only for tuning hyperparameters and training only to report final accuracy). In 589 don't need to do the test set they don't care
#       train set for 

# 5-fold cross validation. k-fold cross validation (to find best k run 5-fold CV on training data and record mean CV accuracy and pick k* (highest mean CV accuracy) and retrian on full train set with k*)
#       5 folds because it's computationally affordable 
#       uses CLT to find the true accuracy 

# F1 Score - not same as mAP 

# precision vs recall 
#       use high recall in case where missing a disease or security threat is worse than a false alarm

# Mean CV Accuracy vs mAP vs mAP%0.5

# perceptron algorithm 
#       linear binary classifier -- it learns a straight line (or hyperplane in higher dimensions) to separate data points into two distinct classes (e.g., Class +1 and Class -1)
#       If dot product is positive them same class, if negative then other class (angle)
#       doesn't use KNN at all. KNN only if a line doesn't work. perceptron for simple Linear Classifier or binary classification

# svm classifier (region boundary that maximizes difference between support vectors). Support vectors = specific data points that sit closest to the dividing line and define the margin.
#       support vector machine
#        since we want a margin gap we do 

# lagrangian multiplier (alpha) to minimize 1/2 ||w||^2 (maximizing the margin) where margin = 2 / ||w||

# soft margin

#    A support vector classifier finds the optimal dividing line between two classes by maximizing the margin, which is the empty geometric space separating the groups. 
#    The algorithm establishes this boundary by creating two parallel guidelines that hug the innermost edges of each data cluster, directly anchoring onto the closest data points known as support vectors. 
#    Through a mathematical process called constrained optimization, the classifier systematically adjusts the angle and position of these guidelines to push them as far apart as possible,
#    effectively minimizing the weight vector of the boundary equation until it locks onto the widest possible gap. 
#    In scenarios where data points overlap and cannot be perfectly split, the algorithm incorporates a soft margin parameter that strategically permits a few misclassified points, ensuring the final dividing line generalizes well to new data rather than overfitting to errors.

# multinomial logistic regression - if we have k-classes 