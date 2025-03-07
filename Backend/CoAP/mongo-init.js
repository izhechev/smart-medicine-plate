
db = db.getSiblingDB('connectedplates');

db.runCommand(
    {
        insert: "users",
        documents: [ { "username": "Admin", "roles": {"Admin": 3621}, "password": "$2a$04$BhnjxWhQYzIUaW.PeCt8DO7V/uHZ2NmHP7LCdwhiRcGLMAbUyChlK", "refreshToken": "" }]
    }
)