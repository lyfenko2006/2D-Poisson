import matplotlib.pyplot as plt
import numpy as np

data = np.genfromtxt('../result/result.csv', delimiter=',', skip_header=1)

grid_points_per_dim = data[:, 0]      # N
step_size = data[:, 1]                # h
max_norm_error = data[:, 2]           # C_norm
l2_norm_error = data[:, 3]            # L2_norm
preconditioner_setup_time = data[:, 4] # Prec_time
solver_iteration_time = data[:, 5]    # Iter_time

plt.figure(figsize=(8, 6))

plt.loglog(step_size, max_norm_error, 'o-', color='red', linewidth=2, label='Maximum norm error')
plt.loglog(step_size, l2_norm_error, 's-', color='blue', linewidth=2, label='L2 norm error')

theoretical_h2 = l2_norm_error[0] * (step_size / step_size[0])**2
plt.loglog(step_size, theoretical_h2, 'k--', label='Theoretical convergence $O(h^2)$')

plt.xlabel('Grid step size $h$', fontsize=12)
plt.ylabel('Error', fontsize=12)
plt.title('Method convergence plot', fontsize=14)
plt.grid(True, which="both", ls="--", alpha=0.7)
plt.legend(fontsize=12)

plt.savefig('../result/convergence_plot.png', bbox_inches='tight')
plt.show()

plt.figure(figsize=(8, 6))

system_size = (grid_points_per_dim - 1)**2

plt.plot(system_size, preconditioner_setup_time, 'o-', color='green', linewidth=2, label='ILU2 preconditioner setup time')
plt.plot(system_size, solver_iteration_time, 's-', color='orange', linewidth=2, label='BiCGStab iteration time')

plt.xlabel('Linear system size $(N-1)^2$', fontsize=12)
plt.ylabel('Time (seconds)', fontsize=12)
plt.title('Solution time vs problem size', fontsize=14)
plt.grid(True, ls="--", alpha=0.7)
plt.legend(fontsize=12)

plt.savefig('../result/time_plot.png', bbox_inches='tight')
plt.show()