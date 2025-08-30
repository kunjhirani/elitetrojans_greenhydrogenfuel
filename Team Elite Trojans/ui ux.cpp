#include <Wt/WApplication.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WLineEdit.h>
#include <Wt/WText.h>
#include <Wt/WPushButton.h>
#include <Wt/WTemplate.h>
#include <Wt/WBootstrapTheme.h>
#include <Wt/WFormWidget.h>
#include <Wt/WMessageBox.h>
#include <Wt/WEnvironment.h>

class StudentApp : public Wt::WApplication {
public:
    StudentApp(const Wt::WEnvironment& env) : Wt::WApplication(env) {
        setTitle("🎓 Student Management System");

        // Apply Bootstrap theme
        auto theme = std::make_shared<Wt::WBootstrapTheme>();
        theme->setVersion(Wt::BootstrapVersion::v3);
        setTheme(theme);

        useStyleSheet("https://cdn.jsdelivr.net/npm/bootstrap@5.3.3/dist/css/bootstrap.min.css");

        // Main container with padding
        auto container = root()->addWidget(std::make_unique<Wt::WContainerWidget>());
        container->setStyleClass("container mt-5");

        container->addWidget(std::make_unique<Wt::WText>("<h2 class='mb-4 text-center'>🎓 Student Registration</h2>"));

        // Form fields
        auto nameInput = container->addWidget(std::make_unique<Wt::WLineEdit>());
        nameInput->setPlaceholderText("👤 Enter Full Name");
        nameInput->setStyleClass("form-control mb-3");

        auto rollInput = container->addWidget(std::make_unique<Wt::WLineEdit>());
        rollInput->setPlaceholderText("🔢 Enter Roll Number");
        rollInput->setStyleClass("form-control mb-3");

        auto marksInput = container->addWidget(std::make_unique<Wt::WLineEdit>());
        marksInput->setPlaceholderText("📊 Enter Marks");
        marksInput->setStyleClass("form-control mb-3");

        // Save Button
        auto saveBtn = container->addWidget(std::make_unique<Wt::WPushButton>("💾 Save Student"));
        saveBtn->setStyleClass("btn btn-success w-100 mt-2");

        // Output message
        auto output = container->addWidget(std::make_unique<Wt::WText>());
        output->setStyleClass("alert alert-info mt-3 d-none");

        // Button click event
        saveBtn->clicked().connect([=] {
            if (nameInput->text().empty() || rollInput->text().empty() || marksInput->text().empty()) {
                output->setText("⚠ Please fill all fields!");
                output->setStyleClass("alert alert-danger mt-3");
            } else {
                output->setText("✅ Student Saved:<br><b>Name:</b> " + nameInput->text() +
                                "<br><b>Roll No:</b> " + rollInput->text() +
                                "<br><b>Marks:</b> " + marksInput->text());
                output->setStyleClass("alert alert-success mt-3");
            }
            output->removeStyleClass("d-none");
        });
    }
};

Wt::WApplication *createApp(const Wt::WEnvironment& env) {
    return new StudentApp(env);
}

int main(int argc, char **argv) {
    return Wt::WRun(argc, argv, &createApp);
}