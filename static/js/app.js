/* Shared helpers for every page of the Student Management System */

// Escape text before putting it into innerHTML (prevents HTML/script injection)
function esc(value)
{
    return String(value ?? "").replace(/[&<>"']/g, c => ({
        "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;"
    }[c]));
}

function $(id) { return document.getElementById(id); }

// Show a success / error box (element with id="alert")
function showAlert(text, type)
{
    const box = $("alert");
    if (!box) { alert(text); return; }
    box.textContent = text;
    box.className = "alert show " + (type || "success");
}

function hideAlert()
{
    const box = $("alert");
    if (box) box.className = "alert";
}

// fetch() wrapper: always resolves to { ok, status, data }
async function api(url, options)
{
    try
    {
        const response = await fetch(url, options);
        let data = null;
        try { data = await response.json(); } catch (e) { data = null; }
        return { ok: response.ok, status: response.status, data: data };
    }
    catch (e)
    {
        return { ok: false, status: 0, data: { message: "Cannot reach the server. Is it running?" } };
    }
}

function postJson(url, payload)
{
    return api(url, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify(payload)
    });
}

function errorText(result)
{
    return (result.data && result.data.message) ? result.data.message : "Something went wrong";
}

function formatCgpa(v) { return Number(v).toFixed(2); }

// Reads the six student fields from the form, validates, and returns
// { student } or { error }
function readStudentForm()
{
    const s = {
        roll: Number($("roll").value),
        name: $("name").value.trim(),
        age: Number($("age").value),
        gender: $("gender").value,
        department: $("department").value.trim(),
        cgpa: Number($("cgpa").value)
    };

    if (!$("roll").value || !Number.isInteger(s.roll) || s.roll <= 0) return { error: "Enter a valid roll number" };
    if (!s.name) return { error: "Enter the student's name" };
    if (!$("age").value || !Number.isInteger(s.age) || s.age < 16 || s.age > 100) return { error: "Age must be between 16 and 100" };
    if (!s.gender) return { error: "Select a gender" };
    if (!s.department) return { error: "Enter the department" };
    if ($("cgpa").value === "" || s.cgpa < 0 || s.cgpa > 10) return { error: "CGPA must be between 0 and 10" };

    return { student: s };
}

// Shared navigation bar (call with the id of the active page)
function renderNav(active)
{
    const links = [
        ["/dashboard", "Dashboard", "dashboard"],
        ["/addStudent", "Add", "add"],
        ["/viewStudents", "View", "view"],
        ["/searchStudent", "Search", "search"],
        ["/updateStudent", "Update", "update"],
        ["/deleteStudent", "Delete", "delete"],
        ["/reports", "Reports", "reports"],
        ["/", "Logout", "logout"]
    ];

    const nav = $("navbar");
    if (!nav) return;

    nav.className = "navbar";
    nav.innerHTML =
        '<a class="brand" href="/dashboard">🎓 Student Management</a><nav>' +
        links.map(l => '<a href="' + l[0] + '"' + (l[2] === active ? ' class="active"' : '') + '>' + l[1] + '</a>').join("") +
        "</nav>";
}
