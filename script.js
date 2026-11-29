
let students = JSON.parse(
    localStorage.getItem("students")
) || [];

let editIndex = -1;

function saveData() {
    localStorage.setItem("students", JSON.stringify(students));
}

function openForm(index = -1) {
    document.getElementById("studentForm").reset();

    editIndex = index;

    document.getElementById("formTitle").textContent =
        index === -1 ? "Add New Student" : "Update Student";

    if (index !== -1) {
        const s = students[index];

        document.getElementById("roll").value = s.roll;
        document.getElementById("roll").disabled = true;
        document.getElementById("name").value = s.name;
        document.getElementById("age").value = s.age;
        document.getElementById("course").value = s.course;

        s.marks.forEach((mark, i) => {
            document.getElementById(`mark${i + 1}`).value = mark;
        });
    } else {
        document.getElementById("roll").disabled = false;
    }

    document.getElementById("studentModal").style.display = "flex";
}

function closeForm() {
    document.getElementById("studentModal").style.display = "none";
    document.getElementById("roll").disabled = false;
    editIndex = -1;
}

document.getElementById("studentForm").addEventListener(
    "submit",
    function(event) {
        event.preventDefault();

        const student = {
            roll: Number(document.getElementById("roll").value),
            name: document.getElementById("name").value.trim(),
            age: Number(document.getElementById("age").value),
            course: document.getElementById("course").value.trim(),
            marks: [1, 2, 3, 4, 5].map(i =>
                Number(document.getElementById(`mark${i}`).value)
            )
        };

        if (
            student.roll < 1 ||
            !student.name ||
            student.age < 1 ||
            student.age > 100 ||
            !student.course ||
            student.marks.some(m => !Number.isFinite(m) || m < 0 || m > 100)
        ) {
            alert("Please enter valid student details and marks.");
            return;
        }

        const duplicate = students.some((s, i) =>
            s.roll === student.roll && i !== editIndex
        );

        if (duplicate) {
            alert("This roll number already exists!");
            return;
        }

        if (editIndex === -1) {
            students.push(student);
            alert("Student added successfully!");
        } else {
            students[editIndex] = student;
            alert("Student updated successfully!");
        }

        saveData();
        displayStudents();
        closeForm();
    }
);

function displayStudents() {
    const table = document.getElementById("studentTable");
    const search = document.getElementById("searchInput")
        .value.toLowerCase();

    table.innerHTML = "";

    const filteredStudents = students.filter(s =>
        s.name.toLowerCase().includes(search) ||
        String(s.roll).includes(search)
    );

    filteredStudents.forEach(s => {
        const percentage =
            s.marks.reduce((total, mark) => total + mark, 0) / 5;

        const index = students.indexOf(s);

        table.innerHTML += `
            <tr>
                <td>${s.roll}</td>
                <td>${escapeHTML(s.name)}</td>
                <td>${s.age}</td>
                <td>${escapeHTML(s.course)}</td>
                <td>${percentage.toFixed(2)}%</td>
                <td>
                    <button class="edit-btn"
                        onclick="openForm(${index})">Edit</button>

                    <button class="delete-btn"
                        onclick="deleteStudent(${index})">Delete</button>
                </td>
            </tr>
        `;
    });

    if (filteredStudents.length === 0) {
        table.innerHTML = `
            <tr>
                <td colspan="6">No students found.</td>
            </tr>
        `;
    }

    updateStatistics();
}

function escapeHTML(value) {
    return value.replace(/[&<>"']/g, character => ({
        "&": "&amp;",
        "<": "&lt;",
        ">": "&gt;",
        '"': "&quot;",
        "'": "&#39;"
    })[character]);
}

function deleteStudent(index) {
    const confirmDelete = confirm(
        "Are you sure you want to delete this student?"
    );

    if (confirmDelete) {
        students.splice(index, 1);
        saveData();
        displayStudents();
        alert("Student deleted successfully!");
    }
}

function updateStatistics() {
    document.getElementById("totalStudents").textContent =
        students.length;

    const courses = new Set(
        students.map(s => s.course.toLowerCase())
    );

    document.getElementById("totalCourses").textContent =
        courses.size;

    let average = 0;

    if (students.length > 0) {
        const total = students.reduce((sum, s) => {
            return sum +
                s.marks.reduce((a, b) => a + b, 0) / 5;
        }, 0);

        average = total / students.length;
    }

    document.getElementById("averagePercentage").textContent =
        average.toFixed(2) + "%";
}

// Display saved records when website opens
displayStudents();
