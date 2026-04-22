// Get userId from localStorage
const userId = localStorage.getItem('userId');

// Redirect if not logged in
if (!userId) {
    window.location.href = '/login';
}

// Function to fetch and update data
async function refreshData() {
    try {
        const response = await fetch(`/api/summary?userId=${userId}`);
        const data = await response.json();

        // Update nutrition values
        document.getElementById('calories-consumed').textContent = data.total_calories || 0;
        document.getElementById('protein-value').textContent = data.total_protein || 0;
        document.getElementById('carbs-value').textContent = data.total_carbs || 0;
        document.getElementById('fat-value').textContent = data.total_fat || 0;
        document.getElementById('net-calories-value').textContent = data.net_calories || 0;
        
        // Update progress bar
        const progress = Math.min(100, ((data.total_calories || 0) / 2000) * 100);
        document.getElementById('calorie-progress').style.width = progress + '%';
        
        // Update stats
        document.getElementById('food-entries').textContent = data.foods?.length || 0;
        document.getElementById('activity-entries').textContent = data.workouts?.length || 0;
        
        // Update profile
        if (data.user) {
            document.getElementById('profile-age').textContent = data.user.age + ' years';
            document.getElementById('profile-weight').textContent = data.user.weight + ' kg';
            document.getElementById('profile-height').textContent = data.user.height + ' cm';
            document.getElementById('profile-goal').textContent = data.user.goal;
            document.getElementById('member-since-date').textContent = data.user.memberSince;
        }
    } catch (error) {
        console.error('Error fetching data:', error);
    }
}

// Logout function
function logout() {
    localStorage.removeItem('userId');
    window.location.href = '/login';
}

// Run when page loads
refreshData();

// Attach logout to button
document.addEventListener('click', function(e) {
    if (e.target.closest('.logout-btn, #logout-btn')) {
        e.preventDefault();
        logout();
    }
});

// Auto-refresh every 30 seconds
setInterval(refreshData, 30000);
