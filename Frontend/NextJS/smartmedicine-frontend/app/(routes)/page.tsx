import { useAuth } from "../_lib/auth";

export default async function Home() {
  const auth = useAuth();
  const user = await auth.getUser();

  return (
    <div className="container mx-auto p-10">
      <header className="text-center mb-8">
        
        <h1 className="text-4xl font-bold text-gray-800">{user && <p>Hello, {user.fullName}!</p>}</h1>
        <p className="text-lg text-gray-600">Controlling the environment is key in drug manufacturing. Explore and manage plate conditions effortlessly.</p>
      </header>

      <section className="grid grid-cols-1 md:grid-cols-2 gap-8">
        <div className="bg-blue-100 rounded-lg p-6">
          <h2 className="text-xl font-bold text-blue-800 mb-4">Plate Conditions Overview</h2>
          <p className="text-gray-700">Small changes in conditions can impact medicine quality. Here, you can monitor and analyze the circumstances of each plate to ensure optimal production quality.</p>
        </div>
        <div className="bg-green-100 rounded-lg p-6">
          <h2 className="text-xl font-bold text-green-800 mb-4">Organize and Monitor</h2>
          <p className="text-gray-700">Create groups to improve organization and monitoring. Grouping plates makes it easier to manage and track their conditions effectively, ensuring stability.</p>
        </div>
      </section>
      <section className="bg-yellow-100 rounded-lg p-6 mt-8">
        <h2 className="text-xl font-bold text-yellow-800 mb-4">Stay Up-to-Date with Alarming Feature</h2>
        <p className="text-gray-700">Our alarming feature keeps you informed about any critical changes or deviations in plate conditions. Stay on top of potential issues and maintain quality standards with real-time alerts.</p>
      </section>
    </div>
  );
}
