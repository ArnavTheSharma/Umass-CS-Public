# Multivariate Regression
# We have f_theta(x) where x is a single attribute we are testing and theta's are the coefficients we want to predict (if linear theta_0 + theta_1 * x) and (if nonlinear sm else added like theta_2 * sin(x))
#       We have nonlinear terms like sin(x) if they might tell us something interesting
#       for example instead of just x we had x_1 x_2 x_3 where x_1 is the number of bedrooms and x_2 is area, then theta_2 * (x_1/x_2) might be an interesting pattern

# J(theta_0, theta_1, theta_2) is the gradient (vector of all partials)
#       For this we do the average of every training instance's error (y(x) - f(x, theta_0, theta_1, theta_2))

# To minimize error of each theta_i we do f_i - alpha * partial_J/partial_i
# don't forget feature normalization for regression
#       min max normalization everything w.r.t. their own feature mins and maxes like knn
#       Otherwise increasing theta_i for a feature that's naturaly a small number (e.g. number of bedrooms) doesn't change the prediction as much as it should, but changing the area does

